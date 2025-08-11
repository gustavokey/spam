#ifndef INSTRUCTIONS_H_INCLUDED
#define INSTRUCTIONS_H_INCLUDED

#define PACKAGE_TINYCC()     "^c-compiler/tinycc https://repo.or.cz/tinycc.git" \
                             ">> /bin/sh -c configure" \
                             ">> /usr/bin/make make -j12"

#define PACKAGE_FOOT()       "^emulator-terminal/foot https://codeberg.org/dnkl/foot.git" \
                             "@bld/release" \
                             ".CFLAGS=-O3" \
                             ">> /usr/bin/meson meson --buildtype=release --prefix=/usr -Db_lto=true ../.." \
                             ">> /usr/bin/ninja ninja"

#define PACKAGE_KAKOUNE()    "^text-editor/kakoune https://github.com/mawww/kakoune.git" \
                             ">> /usr/bin/make make -j12"

#define PACKAGE_RAYLIB()     "^dev-games/raylib https://github.com/raysan5/raylib.git" \
                             "~src" \
                             ">> /usr/bin/make make -j12 GLFW_LINUX_ENABLE_WAYLAND=TRUE GLFW_LINUX_ENABLE_X11=FALSE PLATFORM=PLATFORM_DESKTOP"

#define PACKAGE_CURL()       "^dev-libs/curl https://curl.se/download/curl-8.14.1.tar.gz" \
                             ">> /bin/sh sh -c './configure --with-openssl'" \
                             ">> /usr/bin/make make -j12"


#define PACKAGE_LIBTORRENT() "^dev-libs/libtorrent https://github.com/arvidn/libtorrent.git" \
                             "@build" \
                             ">> /usr/bin/cmake cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=14 -G Ninja .. -Dstatic_runtime=ON -DBUILD_SHARED_LIBS=OFF" \
                             ">> /usr/bin/ninja ninja"

#define PACKAGE_QEMU()       "^dev-system/qemu https://download.qemu.org/qemu-10.1.0-rc1.tar.xz" \
                             ">> /bin/sh sh -c ./configure" \
                             ">> /usr/bin/make make -j12"

#define PACKAGE_ZLIB()       "^dev-libs/zlib https://github.com/madler/zlib.git" \
                             "+build" \
                             ">> /usr/bin/cmake cmake -S . -B build -D CMAKE_EXE_LINKER_FLAGS=-static -D CMAKE_SHARED_LINKER_FLAGS=-static"

#define PACKAGE_LIBDEFLATE() "^dev-libs/libdeflate https://github.com/ebiggers/libdeflate/archive/refs/tags/v1.24.tar.gz" \
                             "+build" \
                             ">> /usr/bin/cmake cmake -B build" \
                             ">> /usr/bin/cmake cmake --build build"

#define PACKAGE_LIBARCHIVE() "^dev-libs/libarchive https://github.com/libarchive/libarchive.git" \
                             ">> /bin/sh sh -c build/autogen.sh" \
                             ">> /bin/sh sh -c ./configure" \
                             ">> /usr/bin/make make -j12"

#define PACKAGE_LIBGIT2()    "^dev-libs/libgit2 https://github.com/libgit2/libgit2/archive/refs/tags/v1.9.1.tar.gz" \
                             "@build" \
                             ">> /usr/bin/cmake cmake .. -DBUILD_SHARED_LIBS=OFF -DBUILD_TESTS=OFF -DLINK_WITH_STATIC_LIBRARIES=ON" \
                             ">> /usr/bin/cmake cmake --build ."

#define PACKAGE_OPENSSL()    "^dev-libs/openssl https://github.com/openssl/openssl/releases/download/openssl-3.5.2/openssl-3.5.2.tar.gz" \
                             ">> /bin/sh sh -c ./Configure" \
                             ">> /usr/bin/make make -j12"

#define PACKAGE_NGHTTP2()    "^dev-libs/nghttp2 https://github.com/nghttp2/nghttp2/releases/download/v1.66.0/nghttp2-1.66.0.tar.gz" \
                             ">> /bin/sh -c ./configure" \
                             ">> /usr/bin/make make -j12"

#define PACKAGE_NGHTTP3()    "^dev-libs/nghttp3 https://github.com/ngtcp2/nghttp3/releases/download/v1.11.0/nghttp3-1.11.0.tar.gz" \
                             ">> /bin/sh -c ./configure" \
                             ">> /usr/bin/make make -j12"

#define PACKAGE_LIBHTTP      "^dev-libs/libhttp https://github.com/lammertb/libhttp.git" \
                             ">> /usr/bin/make make -j12"

#define PACKAGE_SPAM()       "^dev-system/spam https://codeberg.org/m4ya/spam.git" \
                             ">> /usr/bin/cc cc nob.c -o nob" \
                             ">> ./nob nob"


#endif // INSTRUCTIONS_H_INCLUDED
