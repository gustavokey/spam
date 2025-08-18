#ifndef BUILD_H_INCLUDED
#define BUILD_H_INCLUDED

extern inline btrC_String build_instructions_load(void);
intern inline void        build_instructions_unload(btrC_String builds);
intern inline RCode       build_package(s8 *instructions, s8 *pkg);
intern inline s8          *build_find_commands(s8 *instructions, bool *done);
intern inline void        build_should_mkdir(s8 *instructions);
intern inline void        build_should_setenv(s8 *instructions);
extern inline RCode       build_routine(btrC_String instructions, btrC_String homepath, s8 *filepath, s8 **pkg);

#endif // BUILD_H_INCLUDED
