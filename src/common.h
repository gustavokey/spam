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

#define RCode u8

// main.c
#define FILEPATH_BUFFER 256
#define NAME_BUFFER     32
#define SPAM_PATH         ".local/share/spam"
#define PACKAGES_PATH     SPAM_PATH"/packages"
#define INSTRUCTIONS_PATH SPAM_PATH"/src/instructions.h"

// https.h
#define HOST_SIZE     256
#define URLPATH_SIZE  256
#define REQUEST_SIZE  512
#define RESPONSE_SIZE 4096
#define PORT 443

#endif // CONFIG_H_INCLUDED
