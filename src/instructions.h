#ifndef INSTRUCTIONS_H_INCLUDED
#define INSTRUCTIONS_H_INCLUDED

#define BUILD_TINYCC()     "^dev-compiler/tinycc"    \
                           ">> /bin/sh -c configure" \
                           ">> /usr/bin/make make -j12"

#define BUILD_RAYLIB()     "^dev-games/raylib" \
                           ":src"              \
                           ">> /usr/bin/make make -j12 GLFW_LINUX_ENABLE_WAYLAND=TRUE GLFW_LINUX_ENABLE_X11=FALSE PLATFORM=PLATFORM_DESKTOP"

#define BUILD_QEMU()       "^dev-system/qemu"             \
                           ">> /bin/sh sh -c ./configure" \
                           ">> /usr/bin/make make -j12"

#define BUILD_CURL()       "^dev-network/curl" \
                           ">> /bin/sh sh -c './configure --with-openssl --disabled-shared'" \
                           ">> /usr/bin/make make -j12"

#define BUILD_LIBARCHIVE() "^dev-archive/libarchive"           \
                           ">> /bin/sh sh -c build/autogen.sh" \
                           ">> /bin/sh sh -c ./configure"      \
                           ">> /usr/bin/make make -j12"

#define BUILD_KAKOUNE()    "^text-editor/kakoune" \
                           ">> /usr/bin/make make -j12"

#define BUILD_FOOT()       "^emulator-terminal/foot" \
                           "@bld/release"            \
                           ".CFLAGS=-O3"             \
                           ">> /usr/bin/meson meson --buildtype=release --prefix=/usr -Db_lto=true ../.." \
                           ">> /usr/bin/ninja ninja"


#define BUILD_LIBTORRENT() "^dev-network/libtorrent" \
                           "@build"                  \
                           ">> /usr/bin/cmake cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=14 -G Ninja .. -Dstatic_runtime=ON -DBUILD_SHARED_LIBS=OFF" \
                           ">> /usr/bin/ninja ninja"

#define BUILD_LIBDEFLATE() "^dev-archive/libdeflate"       \
                           "+build"                        \
                           ">> /usr/bin/cmake cmake bulid" \
                           ">> /usr/bin/cmake cmake --build build"

#define BUILD_LIBGIT2()    "^dev-git/libgit2"           \
                           "@build"                     \
                           ">> /usr/bin/cmake cmake .." \
                           ">> /usr/bin/cmake cmake --build ."

#define BUILD_SPAM()       "^dev-system/spam"               \
                           ">> /usr/bin/cc cc nob.c -o nob" \
                           ">> ./nob nob"

#endif // INSTRUCTIONS_H_INCLUDED
