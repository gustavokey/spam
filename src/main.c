#define MAX_FMT_BUFFERS 16
#define MAX_FMT_BUFFER 1024
#define BETTER_C_ALL
#include "betterC.h"

#include "archive.h"

#include "config.h"
#include "repositories.h"
#include "build_instructions.h"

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
  RC_REPOSITORY_NULL,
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

void help(void)
{
  printf("Usage: | spam [ -a ] package-name" "\n");
  printf("       | spam [ -l ]"              "\n");
  printf("       | spam [ --sync | -l ]"     "\n");
  return;
}

i32 main(i32 argc, i8 **argv)
{
  bool arg               = false;
  u8   rc                = 0;
  i8   sel               = 0;
  i8   *flag             = NULL;
  i8   **packages        = NULL;
  i8   *repository_begin = NULL;
  string repository      = {0};
  string instructions    = {0};
  string homepath        = {0};
  i8 filepath[FILEPATH_BUFFER + PACKAGE_NAME_BUFFER] = {0};

  const i8 *options[] = {
    [OPTION_ASK]  = "-a",
    [OPTION_LIST] = "-l",
    [OPTION_SYNC] = "--sync",
  };

  const i8 *rcodes[] = {
    [RC_SUCCESS]               = "RC_SUCCESS",
    [RC_NULL]                  = "RC_NULL",
    [RC_ARGC_INSUFICIENT]      = "RC_ARGC_INSUFICIENT",
    [RC_ARGV1_NULL]            = "RC_ARGV1_NULL",
    [RC_ARGV_UNKNOWN]          = "RC_ARGV_UNKNOWN",
    [RC_PACKAGE_NULL]          = "RC_PACKAGE_NULL",
    [RC_REPOSITORY_NULL]       = "RC_REPOSITORY_NULL",
    [RC_MISSING_PACKAGE_BUILD] = "RC_MISSING_PACKAGE_BUILD",
    [RC_URL_UNKNOWN]           = "RC_URL_UNKNOWN",
    [RC_URL_UNKNOWN_SIZE]      = "RC_URL_UNKNOWN_SIZE",
    [RC_CURL_ERROR]            = "RC_CURL_ERROR",
    [RC_CURL_EMPTY_FILE]       = "RC_CURL_EMPTY_FILE",
    [RC_UNTAR_ERROR]           = "RC_UNTAR_ERROR",
    [RC_BUFFER_OVERFLOW]       = "RC_BUFFER_OVERFLOW",
    [RC_UNKNOWN_ERROR]         = "RC_UNKNOWN_ERROR",
  };

// === Error Check ===============================================================================================================
  rc = RC_SUCCESS;

  if (argc < 2 )
    { SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_ARGC_INSUFICIENT]); help(); return RC_ARGC_INSUFICIENT; }

  if (argv[1] == NULL)
    { SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_ARGV1_NULL]); help(); return RC_ARGV1_NULL; }

  flag = argv[1];

  for (u32 i = 0; i < OPTION_COUNT && !arg; ++i)
    { sel = i; arg = strcmp(flag, options[i]) == 0 ? true : false; }

  if (!arg)
    { SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_ARGV_UNKNOWN]); help(); return RC_ARGV_UNKNOWN; }
// ==============================================================================================================================

  printf("====[ System's Package Manager ]===============================================================..." "\n");

  homepath = str( pkgs_repo_spam_path() );

  repository = pkgs_repo_load("src/repositories.h"); // TODO: relative path to absolute

  instructions = build_instructions_load("src/build_instructions.h");

  repository_begin = repository.ptr;

  if (repository.ptr == NULL)
    { SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_REPOSITORY_NULL]); return RC_REPOSITORY_NULL; }

  SPAMLOG("spam", "main(%d, (i8 **)%p)", argc, argv);

  switch (sel)
  {
    case OPTION_LIST:
      printf("%s\n", repository.ptr);

      break;
    case OPTION_SYNC:
      SPAMTODO("spam", "pkgs_repo_sync()");

      break;
    case OPTION_ASK:
      SPAMTODO("spam", "build dependencies");
      SPAMTODO("spam", "ask user confirmation");

      packages = argv + 2;

      if (packages == NULL)
      {
        SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[RC_PACKAGE_NULL]);
        rc = RC_PACKAGE_NULL;
        break;
      }

      rc = build_routine(instructions, repository, homepath, filepath, packages);

      if (rc != RC_SUCCESS)
      {
        SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[rc]);
        return rc;
      }

      break;
    default:
      SPAMERROR("spam", "Unknown error");
      break;
  }

  repository.ptr = repository_begin;

  pkgs_repo_unload(repository);
  build_instructions_unload(instructions);

  return rc;
}

#include "download.c"
#include "clone.c"
#include "untar.c"
#include "build.c"
