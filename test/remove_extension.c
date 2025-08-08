#define BETTER_C_ALL
#include "betterC.h"

i32 main(void)
{
  i8 str_new_rw[] = "string-v1.0.tar.xz";
  i8 str_old_rw[] = "string-v1.0.tar.xz";
  i8 *ext = NULL;

  ext = strnoext2(str_new_rw, 2);

  if (str_new_rw == NULL)
  {
    BETTER_CLOG("remove_extension", "str_new_rw = (i8 *)null");
    BETTER_CERROR("remove_extension", "RC: Failed");

    return 1;
  }

  BETTER_CLOG("remove_extension", "Running: remove  '%s'", str_new_rw);

  *ext = '.';

  BETTER_CLOG("remove_extension", "Running: restore '%s'", str_new_rw);

  BETTER_CLOG("remove_extension", "RC: Successful");

  return 0;
}

