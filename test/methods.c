#define BETTER_C_ALL
#include "../resources/betterC.h"

typedef struct Methods {
  void (*print)(const i8 *s, ...);
  i32 (*add)(i32 x, i32 y);
} Methods;

static void PrintFunction(const i8 *s, ...)
{
  va_list args;
  va_start(args, s);
  vprintf(s, args);
  va_end(args);
  return;
}

static i32 AddI32(i32 x, i32 y)
{
  return (x + y);
}

i32 main(void)
{
  Methods m = { .print = PrintFunction, .add = AddI32 };
  Methods *ptrm = &m;

  m.print("m.print()     => 'string %d'\n", 420);
  ptrm->print("ptrm->print() => 'string %d'\n", 420);

  m.print("m.add()       => %d\n", m.add(1, 2));
  ptrm->print("ptrm->add()   => %d\n", ptrm->add(1, 2));

  return 0;
}
