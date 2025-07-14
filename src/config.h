#ifndef CONFIG_H_INCLUDED
#define CONFIG_H_INCLUDED

#ifdef DEBUG_TRACEBACK
#  define SPAMLOG         BETTER_CLOG
#  define SPAMERROR       BETTER_CERROR
#  define SPAMTODO        BETTER_CTODO
#else
#  define SPAMLOG(s, ...)  
#  define SPAMERROR(s, ...)
#  define SPAMTODO(s, ...) 
#endif // DEBUG_TRACEBACK

#define URL_BUFFER      128
#define FILEPATH_BUFFER 256

#define BUILD_PATH    ".local/spam/build"
#define PACKAGES_PATH ".local/spam/packages"


#endif // CONFIG_H_INCLUDED
