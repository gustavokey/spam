#define BETTER_C_ALL
#include "./resources/betterC.h"

#ifdef USE_GCC
#define CC      "gcc"
#define CC_PATH "/usr/bin/"CC
#else
#define CC      "tcc"
#define CC_PATH "/usr/local/bin/"CC
#endif // USE_GCC || USE_TCC

#ifdef DEBUG_SYMBOLS
#  define CFLAGS "-ggdb", "-Wall", "-Wextra", "-DDEBUG_TRACEBACK"
#else
#  define CFLAGS "-Wall", "-Wextra", "-DDEBUG_TRACEBACK"
#endif // DEBUG_SYMBOLS

#define RESOURCES    "./resources"

#define INCLUDE_BETTERC    RESOURCES
#define INCLUDE_GIT2       RESOURCES"/libgit2/include"
#define INCLUDE_NGHTTP2    RESOURCES"/nghttp2/src"
#define INCLUDE_NGHTTP3    RESOURCES"/nghttp3/src"
#define INCLUDE_LIBARCHIVE RESOURCES"/libarchive/libarchive"
#define INCLUDE_ZLIB       RESOURCES"/zlib"

#define LIBS_GIT2       RESOURCES"/libgit2/build"
#define LIBS_NGHTTP2    RESOURCES"/nghttp2/lib/.libs"
#define LIBS_NGHTTP3    RESOURCES"/nghttp3/lib/.libs"
#define LIBS_LIBARCHIVE RESOURCES"/libarchive/.libs"
#define LIBS_ZLIB       RESOURCES"/zlib"
#define STATIC_LIBS  \
  "-l:libgit2.a",    \
  "-l:libcurl.a",    \
  "-l:libssl.a",     \
  "-l:libcrypto.a",  \
  "-l:libnghttp2.a", \
  "-l:libnghttp3.a", \
  "-l:libcares.a",   \
  "-l:libpsl.a",     \
  "-l:libarchive.a", \
  "-l:libacl.a",     \
  "-l:libz.a",       \
  "-l:liblzma.a"

i32 main(i32 argc, i8 **argv)
{
  int rc = 0;

  if (argc > 1)
    ++argv;

  if (strcmp(*argv, "--no-rebuild") != 0) // Rebuild
  {
    rc = cmd( CC_PATH, CC, "nob.c", "-o", "nob", "-DDEBUG_SYMBOLS" );
    if (rc)
      return rc;

    return cmd( "./nob", "nob", "--no-rebuild", *(argv) );
  }
  else // Build
  {
    mkd("./build");

    rc = cmd( CC_PATH,
              CC,
              CFLAGS,
              "-I"INCLUDE_BETTERC,
              "-I"INCLUDE_GIT2,
              "-L"INCLUDE_NGHTTP2,
              "-L"INCLUDE_NGHTTP3,
              "-L"INCLUDE_LIBARCHIVE,
              "-L"INCLUDE_ZLIB,
              "./src/main.c", "-o", "./build/spam",
              "-L"LIBS_GIT2,
              "-L"LIBS_NGHTTP2,
              "-L"LIBS_NGHTTP3,
              "-L"LIBS_LIBARCHIVE,
              "-L"LIBS_ZLIB,
              STATIC_LIBS,
              "-DCURL_STATIC" );
    if (rc)
      return rc;

    if (argc > 2)
    {
      ++argv;

      if (strcmp(*argv, "--build-tests") == 0)
      {
        cmd( CC_PATH,
             CC,
             CFLAGS,
             "-I"INCLUDE_BETTERC,
             "-L"INCLUDE_LIBARCHIVE,
             "-L"INCLUDE_ZLIB,
             "./test/untar.c", "-o", "./test/untar",
             "-L"LIBS_LIBARCHIVE,
             "-L"LIBS_ZLIB,
             "-l:libarchive.a",
             "-l:libacl.a",
             "-l:libz.a",
             "-l:liblzma.a" );

        cmd( CC_PATH,
             CC,
             "-ggdb", "-Wall", "-Wextra",
             "-I"INCLUDE_BETTERC,
             "./test/remove_extension.c", "-o", "./test/remove_extension" );

        cmd( CC_PATH,
             CC,
             "-ggdb", "-Wall", "-Wextra",
             "-I"INCLUDE_BETTERC,
             "./test/cmd_sh.c", "-o", "./test/cmd_sh" );

        cmd( CC_PATH,
             CC,
             "-ggdb", "-Wall", "-Wextra",
             "-I"INCLUDE_BETTERC,
             "./test/environment.c", "-o", "./test/environment" );
      }
      else if (strcmp(*argv, "--run-tests") == 0)
      {
        cmd( CC_PATH,
             CC,
             "-ggdb", "-Wall", "-Wextra",
             "-I"INCLUDE_BETTERC,
             "-L"INCLUDE_LIBARCHIVE,
             "-L"INCLUDE_ZLIB,
             "./test/untar.c", "-o", "./test/untar",
             "-L"LIBS_LIBARCHIVE,
             "-L"LIBS_ZLIB,
             "-l:libarchive.a",
             "-l:libacl.a",
             "-l:libz.a",
             "-l:liblzma.a" );

        cmd( CC_PATH,
             CC,
             "-ggdb", "-Wall", "-Wextra",
             "-I"INCLUDE_BETTERC,
             "./test/remove_extension.c", "-o", "./test/remove_extension" );

        cmd( CC_PATH,
             CC,
             "-ggdb", "-Wall", "-Wextra",
             "-I"INCLUDE_BETTERC,
             "./test/cmd_sh.c", "-o", "./test/cmd_sh" );

        cmd( CC_PATH,
             CC,
             "-ggdb", "-Wall", "-Wextra",
             "-I"INCLUDE_BETTERC,
             "./test/environment.c", "-o", "./test/environment" );

        changedir( "test" );

        BETTER_CLOG("nob", "Running Tests...");

        BETTER_CLOG("nob", "Test 00: Untar Gzip...");
        rc = cmd( "./untar", "untar" );
        if (rc)
          return rc;

        BETTER_CLOG("nob", "Test 01: Remove Extension...");
        rc = cmd( "./remove_extension", "remove_extension" );
        if (rc)
          return rc;

        BETTER_CLOG("nob", "Test 02: CMD Shell...");
        rc = cmd( "./cmd_sh", "cmd_sh" );
        if (rc)
          return rc;

        BETTER_CLOG("nob", "Test 03: Environment...");
        rc = cmd( "./environment", "environment" );
        if (rc)
          return rc;
      }
      else if (strcmp(*argv, "--update-git") == 0)
      {
        cmd( CC_PATH, CC, "git/update.c", "-o", "git/update" );
        cmd( "git/update", "update" );

        changedir("git/spam");
        cmd( "/usr/bin/git", "git", "add", "." );
        cmd( "/usr/bin/git", "git", "commit", "-m", "'update'" );
        cmd( "/usr/bin/git", "git", "push" );
      }   
      else if (strcmp(*argv, "--launch-gdb") == 0)
      {
        return cmd( "/usr/bin/gdb", "gdb", "./build/spam" );
      }
    }
  }

  return 0;
}
