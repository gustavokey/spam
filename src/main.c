#define MAX_FMT_BUFFERS 16
#define MAX_FMT_BUFFER 1024
#define BETTER_C_ALL
#include "betterC.h"

#include "archive.h"
#include "archive_entry.h"

#include "common.h"
#include "instructions.h"

#include "download.h"
#include "clone.h"
#include "untar.h"
#include "build.h"

enum ArgumentOptions {
  OPTION_ASK,
  OPTION_LIST,
  OPTION_SYNC,

  OPTION_COUNT = OPTION_SYNC + 1,
};

global i8 *options[] = {
  [OPTION_ASK]  = "-a",
  [OPTION_LIST] = "-l",
  [OPTION_SYNC] = "--sync",
};

enum ReturnCodes {
  RC_SUCCESS,
  RC_NULL,
  RC_ARGC_INSUFICIENT,
  RC_ARGV1_NULL,
  RC_ARGV_UNKNOWN,
  RC_PACKAGE_NULL,
  RC_PACKAGEPATH_NULL,
  RC_PACKAGE_UNKNOWN,
  RC_REPOSITORY_NULL,
  RC_INSTRUCTIONS_NULL,
  RC_MISSING_PACKAGE_BUILD,
  RC_URL_UNKNOWN,
  RC_URL_UNKNOWN_SIZE,
  RC_CURL_ERROR,
  RC_CURL_EMPTY_FILE,
  RC_UNTAR_ERROR,
  RC_BUILD_CMD_FAILED,
  RC_BUFFER_OVERFLOW,
  RC_UNKNOWN_ERROR,

  CODES_COUNT = RC_UNKNOWN_ERROR + 1,
};

global i8 *rcodes[] = {
  [RC_SUCCESS]               = "RC_SUCCESS",
  [RC_NULL]                  = "RC_NULL",
  [RC_ARGC_INSUFICIENT]      = "RC_ARGC_INSUFICIENT",
  [RC_ARGV1_NULL]            = "RC_ARGV1_NULL",
  [RC_ARGV_UNKNOWN]          = "RC_ARGV_UNKNOWN",
  [RC_PACKAGE_NULL]          = "RC_PACKAGE_NULL",
  [RC_PACKAGEPATH_NULL]      = "RC_PACKAGEPATH_NULL",
  [RC_PACKAGE_UNKNOWN]       = "RC_PACKAGE_UNKNOWN",
  [RC_REPOSITORY_NULL]       = "RC_REPOSITORY_NULL",
  [RC_INSTRUCTIONS_NULL]     = "RC_INSTRUCTIONS_NULL",
  [RC_MISSING_PACKAGE_BUILD] = "RC_MISSING_PACKAGE_BUILD",
  [RC_URL_UNKNOWN]           = "RC_URL_UNKNOWN",
  [RC_URL_UNKNOWN_SIZE]      = "RC_URL_UNKNOWN_SIZE",
  [RC_CURL_ERROR]            = "RC_CURL_ERROR",
  [RC_CURL_EMPTY_FILE]       = "RC_CURL_EMPTY_FILE",
  [RC_UNTAR_ERROR]           = "RC_UNTAR_ERROR",
  [RC_BUILD_CMD_FAILED]      = "RC_BUILD_CMD_FAILED",
  [RC_BUFFER_OVERFLOW]       = "RC_BUFFER_OVERFLOW",
  [RC_UNKNOWN_ERROR]         = "RC_UNKNOWN_ERROR",
};

btrC_String packages_path(void);
i8*         find_package(i8 *instructions, i8 *pkg);
void        validate_packages(i8 *file, i8 **pkgs);
void        help(void);

i32 main(i32 argc, i8 **argv)
{
  bool  arg                   = false;
  RCode rc                    = 0;
  u8    in                    = 0;
  i8    sel                   = 0;
  i8*   flag                  = NULL;
  i8**  packages              = NULL;
  i8*   pathbase              = NULL;
  btrC_String packagespath    = {0};
  btrC_String instructions    = {0};
  i8 filepath[FILEPATH_BUFFER + NAME_BUFFER] = {0};

// ==== Args Check ================================================================================================================...
  rc = RC_SUCCESS;

  if (argc < 2 )
    { help(); return RC_ARGC_INSUFICIENT; }

  ++argv;

  if (*argv == NULL)
    { help(); return RC_ARGV1_NULL; }

  flag = *argv;

  for (i32 i = 0; i < OPTION_COUNT && !arg; ++i)
    { sel = i; arg = strcmp(flag, options[i]) == 0 ? true : false; }

  if (!arg)
    { SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_ARGV_UNKNOWN]); help(); return RC_ARGV_UNKNOWN; }
// ===============================================================================================================================...

  packagespath = packages_path();           // "$HOME/.local/share/spam/packages"
  instructions = build_instructions_load(); // "$HOME/.local/share/spam/src/instructions.h"

  SPAMLOG("spam", "main(%d, (i8 **)%p)", argc, argv);

  switch (sel)
  {
    case OPTION_LIST: {
      if (instructions.length < 1)
      {
        SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_REPOSITORY_NULL]);
        SPAMLOG("spam", "You should '--sync' before building.");
        return RC_REPOSITORY_NULL;
      }
      else
        printf("%s\n", instructions.ptr);
    } break;

    case OPTION_SYNC: {
      pathbase = fmt("%s/"SPAM_PATH, getenv("HOME"));
      file_copy(pathbase, (char *[]){ "src/instructions.h", NULL });
    } break;

    case OPTION_ASK: {
      if (packagespath.length < 1)
      {
        SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_PACKAGE_NULL]);
        return RC_PACKAGE_NULL;
      }

      if (instructions.length < 1)
      {
        SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_INSTRUCTIONS_NULL]);
        SPAMLOG("spam", "You should '--sync' before building.");
        return RC_INSTRUCTIONS_NULL;
      }

      ++argv;

      packages = argv; // @Note explicitly say what argv is

      if (packages == NULL)
      {
        SPAMLOG("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_PACKAGE_NULL]);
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

      if (rc != RC_SUCCESS)
      {
        SPAMLOG("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[rc]);
        return rc;
      }
    } break;

    default: {
      SPAMLOG("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[rc]);
    } break;
  }

  build_instructions_unload(instructions);

  SPAMLOG("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[rc]);

  return rc;
}

btrC_String packages_path(void)
{
  i8 *home = NULL;
  btrC_String path = {0};

  home = getenv("HOME");

  path = Str( fmt("%s/"PACKAGES_PATH, home) );

  mkd(path.ptr);

  SPAMLOG("spam", "pkgs_packages_path(void) = (btrC_String)%p", &path);

  return path;
}

i8 *find_package(i8 *instructions, i8 *pkg)
{
  i8 *ptr = NULL;
  i8 *pkg_begin = NULL;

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

void validate_packages(i8 *file, i8 **pkgs)
{
  i8 **packages = NULL;
  i8 *found = false;

  packages = pkgs;

  while (*packages != NULL)
  {
    found = find_package(file, *packages);

    if (!found)
      *packages = (i8 *)rcodes[RC_PACKAGE_UNKNOWN];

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
r