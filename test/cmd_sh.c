#define BETTER_C_ALL
#include "betterC.h"

i32 main(void)
{
  cmd_run_str ("/bin/sh sh -c 'ls -lagh'");

  BETTER_CLOG("cmd_sh", "RC: Successful");

  return 0;
}
e