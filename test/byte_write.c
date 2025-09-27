#define BETTER_C_ALL
#include "../resources/betterC.h"

i32 main(void)
{
  btrC_Rawbytes file = file_bytes("./nob.c");
  i64 i = 0;

  file_printhex("./nob.c");

  file_write_raw("nob.copy", file.size, file.data);

  bytes_free(file);

  return 0;
}
