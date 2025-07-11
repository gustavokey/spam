#define BETTER_C_ALL
#include "betterC.h"

#define SPAMLOG         BETTER_CLOG
#define SPAMERROR       BETTER_CERROR
#define SPAMTODO        BETTER_CTODO

#include "repolist.h"
#include "repo.h"
#include "download.h"

enum ArgumentOptions {
  OPTION_ASK,
  OPTION_LIST,
  OPTION_SYNC,

  OPTION_COUNT = OPTION_SYNC + 1,
};

enum ReturnCodes {
  SUCCESS,
  ARGC_INSUFICIENT,
  ARGV1_NULL,
  ARGV_UNKNOWN,
  ARGV2_NULL,
  URL_UNKNOWN,

  CODES_COUNT = URL_UNKNOWN + 1,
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
  bool arg       = false;
  i8 sel         = 0;
  i8 *flag       = NULL;
  i8 *package    = NULL;
  i8 *repository = NULL;
  i8 *pURL       = NULL;
  i8 bURL[256]   = {0};

  i8 *options[] = {
    [OPTION_ASK]  = "-a",
    [OPTION_LIST] = "-l",
    [OPTION_SYNC] = "--sync",
  };

  i8 *rcodes[] = {
    [SUCCESS]  = "SUCCESS",
    [ARGC_INSUFICIENT] = "ARGC_INSUFICIENT",
    [ARGV1_NULL] = "ARGV1_NULL",
    [ARGV_UNKNOWN] = "ARGV_UNKNOWN",
    [ARGV2_NULL] = "ARGV2_NULL",
    [URL_UNKNOWN] = "URL_UNKNOWN",
  };

// === Sanity Check =============================================================================================================
  if (argc < 2 )
    { SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[ARGC_INSUFICIENT]); help(); return ARGC_INSUFICIENT; }

  if (argv[1] == NULL)
    { SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[ARGV1_NULL]); help(); return ARGV1_NULL; }

  flag = argv[1];

  for (u32 i = 0; i < OPTION_COUNT && !arg; ++i)
    { sel = i; arg = strcmp(flag, options[i]) == 0 ? true : false; }

  if (!arg)
    { SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[ARGV_UNKNOWN]); help(); return ARGV_UNKNOWN; }
// ==============================================================================================================================

  printf("============[ System's Package Manager ]============" "\n");

  repository = MAIN_REPOSITORY();

  SPAMLOG("spam", "main(%d, (i8 **)%p)", argc, argv);

  switch (sel)
  {
    case OPTION_LIST:
      repo_pkgs_list();

      break;
    case OPTION_SYNC:
      repo_pkgs_sync();

      break;
    case OPTION_ASK:
      if (argv[2] == NULL)
        { SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[ARGV2_NULL]); return ARGV2_NULL; }

      package = argv[2];

      pURL = repo_pkgs_url(repository, package);

      if (strcmp(pURL, "Unknown") == 0)
        { SPAMERROR("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[URL_UNKNOWN]); return URL_UNKNOWN; }

      memcpy()

      break;
    default:
      SPAMERROR("spam", "Unknown error");
      break;
  }

  SPAMLOG("spam", "main(%d, (i8 **)%p) = %s", argc, argv, rcodes[SUCCESS]);

  return SUCCESS;
}

#include "repo.c"
#include "download.c"
