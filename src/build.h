#ifndef BUILD_H_INCLUDED
#define BUILD_H_INCLUDED

btrC_String build_instructions_load(void);
void        build_instructions_unload(btrC_String builds);
RCode       build_package(s8 *instructions, s8 *pkg);
s8          *build_find_commands(s8 *instructions, bool *done);
void        build_should_mkdir(s8 *instructions);
void        build_should_setenv(s8 *instructions);
RCode       build_routine(btrC_String instructions, btrC_String homepath, s8 *filepath, s8 **pkg);

#endif // BUILD_H_INCLUDED
