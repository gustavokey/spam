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

#define DEFAULT_BUFFER      256
#define PACKAGE_NAME_BUFFER 32
#define URL_BUFFER          128
#define FILEPATH_BUFFER     288

#define BUILD_PATH    "Projects/Programming/C/spam/build"
#define PACKAGES_PATH "Projects/Programming/C/spam/packages"


#endif // CONFIG_H_INCLUDED
