#ifndef BUILD_H_INCLUDED
#define BUILD_H_INCLUDED

btrC_String build_instructions_load(void);
void        build_instructions_unload(btrC_String builds);
RCode       build_package(i8 *instructions, i8 *pkg);
i8          *build_find_commands(i8 *instructions, bool *done);
void        build_should_mkdir(i8 *instructions);
void        build_should_setenv(i8 *instructions);
RCode       build_routine(btrC_String instructions, btrC_String homepath, i8 *filepath, i8 **pkg);

#endif // BUILD_H_INCLUDED
