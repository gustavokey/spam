#include "common.h"

// THIRD-PARTY
#define BETTER_C_ALL
#include "betterC.h"

#define HTTPS_IMPLEMENTATION
#include "https.h"

#include "archive.h"
#include "archive_entry.h"
#include "git2.h"

// SPAM
#include "instructions.h" // @Note name, url, and build
#include "download.h"
#include "clone.h"
#include "untar.h"
#include "build.h"

enum ArgumentOptions {
  OPTION_LIST,
  OPTION_SYNC,
  OPTION_ASK,

  OPTION_COUNT = OPTION_ASK + 1,
};

enum ReturnCodes {
  RC_SUCCESS,
  RC_NULL,
  RC_ARGC_INSUFICIENT,
  RC_ARGV1_NULL,
  RC_ARGV_UNKNOWN,
  RC_PACKAGE_NULL,
  RC_PACKAGE_UNKNOWN,
  RC_REPOSITORY_NULL,
  RC_INSTRUCTIONS_NULL,
  RC_MISSING_PACKAGE_BUILD,
  RC_URL_UNKNOWN,
  RC_URL_UNKNOWN_SIZE,
  RC_LIBGIT2_ERROR,
  RC_HTTPS_ERROR,
  RC_UNTAR_ERROR,
  RC_BUILD_CMD_FAILED,
  RC_BUFFER_OVERFLOW,
  RC_UNKNOWN_ERROR,

  CODES_COUNT = RC_UNKNOWN_ERROR + 1,
};

global const s8 *options[] = {
  [OPTION_LIST] = "-l",
  [OPTION_SYNC] = "--sync",
  [OPTION_ASK]  = "-a",
};

global const s8 *rcodes[] = {
  [RC_SUCCESS]               = "RC_SUCCESS",
  [RC_NULL]                  = "RC_NULL",
  [RC_ARGC_INSUFICIENT]      = "RC_ARGC_INSUFICIENT",
  [RC_ARGV1_NULL]            = "RC_ARGV1_NULL",
  [RC_ARGV_UNKNOWN]          = "RC_ARGV_UNKNOWN",
  [RC_PACKAGE_NULL]          = "RC_PACKAGE_NULL",
  [RC_PACKAGE_UNKNOWN]       = "RC_PACKAGE_UNKNOWN",
  [RC_REPOSITORY_NULL]       = "RC_REPOSITORY_NULL",
  [RC_INSTRUCTIONS_NULL]     = "RC_INSTRUCTIONS_NULL",
  [RC_MISSING_PACKAGE_BUILD] = "RC_MISSING_PACKAGE_BUILD",
  [RC_URL_UNKNOWN]           = "RC_URL_UNKNOWN",
  [RC_URL_UNKNOWN_SIZE]      = "RC_URL_UNKNOWN_SIZE",
  [RC_LIBGIT2_ERROR]         = "RC_LIBGIT2_ERROR",
  [RC_HTTPS_ERROR]           = "RC_HTTPS_ERROR",
  [RC_UNTAR_ERROR]           = "RC_UNTAR_ERROR",
  [RC_BUILD_CMD_FAILED]      = "RC_BUILD_CMD_FAILED",
  [RC_BUFFER_OVERFLOW]       = "RC_BUFFER_OVERFLOW",
  [RC_UNKNOWN_ERROR]         = "RC_UNKNOWN_ERROR",
};

btrC_String packages_path(void);
s8*         find_package(s8 *instructions, s8 *pkg);
void        validate_packages(s8 *file, s8 **pkgs);
void        help(void);

s32 main(s32 argc, s8 **argv)
{
  bool  arg                   = false;
  RCode rc                    = 0;
  u8    in                    = 0;
  s8    sel                   = 0;
  s8*   flag                  = NULL;
  s8**  packages              = NULL;
  s8*   pathbase              = NULL;
  s8*   instructions_src      = NULL;
  btrC_String packagespath    = {0};
  btrC_String instructions    = {0};
  s8 filepath[FILEPATH_BUFFER + NAME_BUFFER] = {0};

// ==== Args Check ================================================================================================================...
  rc = RC_SUCCESS;

  if (argc < 2 )
    { help(); return RC_ARGC_INSUFICIENT; }

  ++argv;

  if (*argv == NULL)
    { help(); return RC_ARGV1_NULL; }

  flag = *argv;

  for (s32 i = 0; i < OPTION_COUNT && !arg; ++i)
    { sel = i; arg = strcmp(flag, options[i]) == 0 ? true : false; }

  if (!arg)
    { SPAMERROR("spam", "main(%d, (s8 **)%p) = %s", argc, argv, rcodes[RC_ARGV_UNKNOWN]); help(); return RC_ARGV_UNKNOWN; }
// ===============================================================================================================================...

  packagespath = packages_path();           // "$HOME/.local/share/spam/packages"
  instructions = build_instructions_load(); // "$HOME/.local/share/spam/src/instructions.h"

  SPAMLOG("spam", "main(%d, (s8 **)%p)", argc, argv);

  switch (sel)
  {
    case OPTION_LIST: {
      if (instructions.length < 1)
      {
        SPAMERROR("spam", "main(%d, (s8 **)%p) = %s", argc, argv, rcodes[RC_REPOSITORY_NULL]);
        SPAMLOG("spam", "You should '--sync' before building.");
        return RC_REPOSITORY_NULL;
      }
      else
        printf("%s\n", instructions.ptr);
    } break;

    case OPTION_SYNC: {
      ++argv;

      instructions_src = *argv; // @Note explicitly say what argv is

      if (!instructions_src)
      {
        SPAMERROR("spam", "Failed: missing 'instruction.h' as argument or invalid");
        rc = RC_INSTRUCTIONS_NULL;
        break;
      }

      pathbase = fmt("%s/"SPAM_PATH"/instructions.h", getenv("HOME"));

      file_copy(pathbase, instructions_src);
    } break;

    case OPTION_ASK: {
      if (packagespath.length < 1)
      {
        SPAMERROR("spam", "main(%d, (s8 **)%p) = %s", argc, argv, rcodes[RC_PACKAGE_NULL]);
        return RC_PACKAGE_NULL;
      }

      if (instructions.length < 1)
      {
        SPAMERROR("spam", "main(%d, (s8 **)%p) = %s", argc, argv, rcodes[RC_INSTRUCTIONS_NULL]);
        SPAMLOG("spam", "You should '--sync' before building.");
        return RC_INSTRUCTIONS_NULL;
      }

      ++argv;

      packages = argv; // @Note explicitly say what argv is

      if (packages == NULL)
      {
        SPAMLOG("spam", "main(%d, (s8 **)%p) = %s", argc, argv, rcodes[RC_PACKAGE_NULL]);
        rc = RC_PACKAGE_NULL;
        break;
      }

      validate_packages(instructions.ptr, packages);

      while (in != 'y' && in != 'Y' && in != 'n')
      {
        printf("Would you like to build these packages? [Y/n] ");
        in = fgetc(stdin);
      }

      if (in == 'n')
        break;

      rc = build_routine(instructions, packagespath, filepath, packages);

    } break;

    default: {
      SPAMLOG("spam", "main(%d, (s8 **)%p) = %s", argc, argv, rcodes[rc]);
    } break;
  }

  build_instructions_unload(instructions);

  SPAMLOG("spam", "main(%d, (s8 **)%p) = %s", argc, argv, rcodes[rc]);

  return rc;
}

btrC_String packages_path(void)
{
  s8 *home = NULL;
  btrC_String path = {0};

  home = getenv("HOME");

  path = Str( fmt("%s/"PACKAGES_PATH, home) );

  mkd(path.ptr);

  SPAMLOG("spam", "pkgs_packages_path(void) = (btrC_String)%p", &path);

  return path;
}

s8 *find_package(s8 *instructions, s8 *pkg)
{
  s8 *ptr = NULL;
  s8 *pkg_begin = NULL;

  pkg_begin = pkg;
  ptr = instructions;

  while(*ptr != '\0')
  {
    if (*ptr == '^')
    {
      ++ptr;

      while (*pkg == *ptr)
      {
        ++pkg;
        ++ptr;
      }

      if (*pkg == '\0' && *ptr == ' ')
      {
        pkg = pkg_begin;
        return ptr;
      }

      pkg = pkg_begin;
    }

    ++ptr;
  }

  return NULL;
}

void validate_packages(s8 *file, s8 **pkgs)
{
  s8 **packages = NULL;
  s8 *found = false;

  packages = pkgs;

  while (*packages != NULL)
  {
    found = find_package(file, *packages);

    if (!found)
      *packages = (s8 *)rcodes[RC_PACKAGE_UNKNOWN];

    ++packages;
  }
  packages = pkgs;

  printf("\n");
  printf("====[ System's Package Manager ]===============================================================..." "\n");
  printf("\n");
  printf("Selected packages:\n");

  while (*packages != NULL)
  {
    if (strcmp(*packages, rcodes[RC_PACKAGE_UNKNOWN]) != 0)
      printf("  >> %s\n", *packages);

    ++packages;
  }

  printf("\n");
  printf("===============================================================================================..." "\n");
  printf("\n");
}

void help(void)
{
  printf("Usage: Build Packages         | spam [ -a ] package-name ..." "\n");
  printf("       Available Packages     | spam [ -l ]"                  "\n");
  printf("       Synchronize Repository | spam [ --sync ]"              "\n");
  return;
}

#include "download.c"
#include "clone.c"
#include "untar.c"
#include "build.c"
