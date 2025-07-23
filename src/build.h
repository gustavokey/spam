#ifndef BUILD_H_INCLUDED
#define BUILD_H_INCLUDED

#include "build_instructions.h"

string build_instructions_load(i8 *path);
void build_instructions_unload(string builds);
u8   build_pkgs(string repository, string homepath, i8 *filepath, i8 **pkg);

#endif // BUILD_H_INCLUDED
