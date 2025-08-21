#ifndef CONFIG_H_INCLUDED
#define CONFIG_H_INCLUDED

#ifdef DEBUG_TRACEBACK
#  define SPAMLOG   BETTER_CLOG
#  define SPAMERROR BETTER_CERROR
#  define SPAMTODO  BETTER_CTODO
#else
#  define SPAMLOG(s, ...)
#  define SPAMERROR(s, ...)
#  define SPAMTODO(s, ...)
#endif // DEBUG_TRACEBACK

#define MAX_FMT_BUFFERS 8
#define MAX_FMT_BUFFER 512

#define RCode s32

// main.c
#define FILEPATH_BUFFER   256
#define NAME_BUFFER       32
#define SPAM_PATH         ".local/share/spam"
#define PACKAGES_PATH     SPAM_PATH"/packages"
#define INSTRUCTIONS_PATH SPAM_PATH"/src/instructions.h"

#endif // CONFIG_H_INCLUDED
