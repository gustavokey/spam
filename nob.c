#!/usr/local/bin/tcc -run -std=c99 -Wall -Wextra -DUSE_GCC -DDEBUG_ENABLE

#define BETTER_C_ALL
#include "./resources/betterC.h"

#ifdef USE_GCC
#define CC      "gcc"
#define CC_PATH "/usr/bin/"CC
#else
#define CC      "tcc"
#define CC_PATH "/usr/local/bin/"CC
#endif // USE_GCC || USE_TCC

#ifdef DEBUG_ENABLE
#  define CFLAGS "-ggdb", "-Wall", "-DDEBUG_TRACEBACK"
#else
#  define CFLAGS "-Wall", "-Wextra"
#endif // DEBUG_ENABLE


#define RESOURCES    "./resources"

#define INCLUDE_BETTERC RESOURCES
#define INCLUDE_GIT2    RESOURCES"/libgit2/include"
#define INCLUDE_NGHTTP2 RESOURCES"/nghttp2/src"
#define INCLUDE_NGHTTP3 RESOURCES"/nghttp3/src"

#define LIBS_GIT2       RESOURCES"/libgit2/build"
#define LIBS_NGHTTP2    RESOURCES"/nghttp2/lib/.libs"
#define LIBS_NGHTTP3    RESOURCES"/nghttp3/lib/.libs"
#define STATIC_LIBS \
  "-l:libgit2.a",   \
  "-l:libcurl.a",   \
  "-l:libssl.a",    \
  "-l:libcrypto.a", \
  "-l:libnghttp2.a",\
  "-l:libcares.a",  \
  "-l:libpsl.a",    \
  "-l:libnghttp3.a"

i32 main(i32 argc, i8 **argv)
{
  mkd("./build");

  cmd( CC_PATH,
       CC,
       CFLAGS,
       "-I"INCLUDE_BETTERC,
       "-I"INCLUDE_GIT2,
       "-L"INCLUDE_NGHTTP2,
       "-L"INCLUDE_NGHTTP3,
       "./src/main.c", "-o", "./build/spam",
       "-L"LIBS_GIT2,
       "-L"LIBS_NGHTTP2,
       "-L"LIBS_NGHTTP3,
       STATIC_LIBS,
       "-lz",
       "-lc",
       "-DCURL_STATIC" );

  return 0;
}
