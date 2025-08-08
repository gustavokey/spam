#define BETTER_C_ALL
#include "betterC.h"

void test_catenv(i8 *env, i8 *new)
{
  i8 *old = NULL;
  i8 *result = NULL;
  i64 length = 0;

  old = getenv(env);

  length = strlen(old);

  result = alloca( sizeof(i8) * (length + strlen(new) + 2) );

  strcpy(result, old);
  *(result + length) = ' ';
  strcat(result, new);

  setenv(env, result, 1);
}

i32 main(void)
{
  i8 *env = NULL;

  setenv("CFLAGS", "-O3", 1);

  env = getenv("CFLAGS");

  BETTER_CLOG("enviroment", "Old CFLAGS: %s", env);

  test_catenv("CFLAGS", "-Wall -Wextra -ggdb -Wpedantic");

  env = getenv("CFLAGS");

  BETTER_CLOG("enviroment", "New CFLAGS: %s", env);

  BETTER_CLOG("enviroment", "RC: Successful");

  return 0;
}
