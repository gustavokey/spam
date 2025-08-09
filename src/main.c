#define MAX_FMT_BUFFERS 16
#define MAX_FMT_BUFFER 1024
#define BETTER_C_ALL
#include "betterC.h"

#include "archive.h"
#include "archive_entry.h"

#include "common.h"

#include "download.h"
#include "clone.h"
#include "untar.h"
#include "build.h"

#include <sys/acl.h>

enum ArgumentOptions {
  OPTION_ASK,
  OPTION_LIST,
  OPTION_SYNC,

  OPTION_COUNT = OPTION_SYNC + 1,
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
  RC_BUFFER_OVERFLOW,
  RC_UNKNOWN_ERROR,

  CODES_COUNT = RC_UNKNOWN_ERROR + 1,
};

global i8 *options[] = {
  [OPTION_ASK]  = "-a",
  [OPTION_LIST] = "-l",
  [OPTION_SYNC] = "--sync",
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
  [RC_BUFFER_OVERFLOW]       = "RC_BUFFER_OVERFLOW",
  [RC_UNKNOWN_ERROR]         = "RC_UNKNOWN_ERROR",
};

void validate_packages(i8 *repository, i8 **pkgs)
{
  i8 **cursor = NULL;
  bool found = false;

  cursor = pkgs;

  while (*cursor != NULL)
  {
    found = pkgs_is_valid(repository, *cursor);

    if (!found)
      *cursor = (i8 *)rcodes[RC_PACKAGE_UNKNOWN];

    ++cursor;
  }
  cursor = pkgs;

  printf("====[ System's Package Manager ]===============================================================..." "\n");
  printf("\n");
  printf("Selected packages:\n");
  while (*cursor != NULL)
  {
    if (strcmp(*cursor, rcodes[RC_PACKAGE_UNKNOWN]) != 0)
      printf("  >> %s\n", *cursor);

    ++cursor;
  }
  printf("\n");
  printf("===============================================================================================..." "\n");
}

void help(void)
{
  printf("Usage: Build Packages         | spam [ -a ] package-name ..." "\n");
  printf("       Available Packages     | spam [ -l ]"                  "\n");
  printf("       Synchronize Repository | spam [ --sync | -l ]"         "\n");
  return;
}

i32 main(i32 argc, i8 **argv)
{
  bool  arg              = false;
  RCode rc               = 0;
  u8    in               = 0;
  i8    sel              = 0;
  i8*   flag             = NULL;
  i8**  packages         = NULL;
  i8*   pathbase         = NULL;
  i8*   repository_begin = NULL;
  string packagespath    = {0};
  string repository      = {0};
  string instructions    = {0};
  i8 filepath[FILEPATH_BUFFER + NAME_BUFFER] = {0};

// ==== Error Check ===============================================================================================================...
  rc = RC_SUCCESS;

  if (argc < 2 )
    { help(); return RC_ARGC_INSUFICIENT; }

  ++argv;

  if (*argv == NULL)
    { help(); return RC_ARGV1_NULL; }

  flag = *argv;

  for (i8 i = 0; i < OPTION_COUNT && !arg; ++i)
    { sel = i; arg = strcmp(flag, options[i]) == 0 ? true : false; }

  if (!arg)
    { SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_ARGV_UNKNOWN]); help(); return RC_ARGV_UNKNOWN; }
// ===============================================================================================================================...

  packagespath = pkgs_packages_path();      // "$HOME/.local/share/spam/packages"
  repository   = pkgs_repository_load();    // "$HOME/.local/share/spam/src/repositories.h"
  instructions = build_instructions_load(); // "$HOME/.local/share/spam/src/instructions.h"

  repository_begin = repository.ptr;

  SPAMLOG("spam", "main(%d, (i8 **)%p)", argc, argv);

  switch (sel)
  {
    case OPTION_LIST: {
      if (repository.length < 1)
      {
        SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_REPOSITORY_NULL]);
        SPAMLOG("spam", "You should '--sync' before building.");
        return RC_REPOSITORY_NULL;
      }
      else
        printf("%s\n", repository.ptr);
    } break;
    case OPTION_SYNC: {
      pathbase = fmt("%s/"SPAM_PATH, getenv("HOME"));
      file_copy(pathbase, (char *[]){ "src/repositories.h", "src/instructions.h", NULL });
    } break;
    case OPTION_ASK: {
      if (packagespath.length < 1)
      {
        SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_PACKAGE_NULL]);
        return RC_PACKAGE_NULL;
      }

      if (repository.length < 1)
      {
        SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_REPOSITORY_NULL]);
        SPAMLOG("spam", "You should '--sync' before building.");
        return RC_REPOSITORY_NULL;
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

      validate_packages(repository.ptr, packages);

      while (in != 'y' && in != 'Y' && in != 'n')
      {
        printf("Would you like to build these packages? [Y/n] ");
        in = fgetc(stdin);
      }

      if (in == 'n')
        break;

      rc = build_routine(instructions, repository, packagespath, filepath, packages);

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

  repository.ptr = repository_begin; // @Note make sure string.ptr points to freeable address
  pkgs_repository_unload(repository);
  build_instructions_unload(instructions);

  return rc;
}

#include "download.c"
#include "clone.c"
#include "untar.c"
#include "build.c"
;
i8*     pkgs_find_url(i8 *repo, i8 *pkg); // Returns the pointer to the matching package url
bool    pkgs_is_valid(i8 *repo, i8 *pkg); // TODO: better name
i32     pkgs_https_download(i8 *url, i8 *path);
RCode   pkgs_download(string repository, string homepath, i8 *filepath, i8 *pkg, u8 *type);

#endif // DOWNLOAD_H_INCLUDED
