#ifndef BUILD_H_INCLUDED
#define BUILD_H_INCLUDED

#include "instructions.h"

string build_instructions_load(i8 *path);
void   build_instructions_unload(string builds);
RCode  build_pkg(i8 *instructions, i8 *pkg);
i8     *build_find_instructions(i8 *instructions, bool *done);
void   build_should_mkdir(i8 *instructions);
void   build_should_setenv(i8 *instructions);
i8     *build_find_pkg(i8 *instructions, i8 *pkg);
RCode  build_routine(string instructions, string repository, string homepath, i8 *filepath, i8 **pkg);

#endif // BUILD_H_INCLUDED
