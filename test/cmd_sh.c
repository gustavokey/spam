#define BETTER_C_ALL
#include "betterC.h"

i32 main(void)
{
  cmd_run_str ("/bin/sh sh -c \"ls -lagh\"");

  return 0;
}
