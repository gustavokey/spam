#ifndef INSTRUCTIONS_H_INCLUDED
#define INSTRUCTIONS_H_INCLUDED

#define PACKAGE_TINYCC() \
  "^c-compiler/tinycc https://repo.or.cz/tinycc.git" \
  ">> /bin/sh sh -c ./configure" \
  ">> /usr/bin/make make -j12"

#define PACKAGE_FOOT() \
  "^emulator-terminal/foot https://codeberg.org/dnkl/foot.git" \
  "@bld/release" \
  ".CFLAGS=-O3" \
  ">> /usr/bin/meson meson --buildtype=release --prefix=/usr -Db_lto=true ../.." \
  ">> /usr/bin/ninja ninja"

#define PACKAGE_KAKOUNE() \
  "^text-editor/kakoune https://github.com/mawww/kakoune.git" \
  ">> /usr/bin/make make -j12"

#define PACKAGE_RAYLIB() \
  "^dev-games/raylib https://github.com/raysan5/raylib.git" \
  "~src" \
  ">> /usr/bin/make make -j12 GLFW_LINUX_ENABLE_WAYLAND=TRUE GLFW_LINUX_ENABLE_X11=FALSE PLATFORM=PLATFORM_DESKTOP"

#define PACKAGE_SDL() \
  "^dev-games/libsdl https://github.com/libsdl-org/SDL/releases/download/release-3.2.22/SDL3-3.2.22.tar.gz" \
  "@build" \
  ">> /usr/bin/cmake cmake .." \
  ">> /usr/bin/make make -j12"

#define PACKAGE_CURL() \
  "^dev-libs/curl https://curl.se/download/curl-8.14.1.tar.gz" \
  ">> /bin/sh sh -c './configure --with-openssl --without-brotli --without-libidn2 --without-zstd --without-librtmp --without-winidn --without-apple-idn --without-msh3 --without-libuv --without-zsh-functions-dir --without-fish-functions-dir'" \
  ">> /usr/bin/make make -j12"

#define PACKAGE_C_ARES() \
  "^dev-libs/c-ares https://github.com/c-ares/c-ares/releases/download/v1.34.5/c-ares-1.34.5.tar.gz" \
  ".CC=gcc" \
  ".CXX=g++" \
  ".CFLAGS=-std=c99" \
  ".CXXFLAGS=-std=c++17" \
  ">> /bin/sh sh -c ./configure" \
  ">> /usr/bin/make make -j12"

#define PACKAGE_QEMU() \
  "^dev-system/qemu https://download.qemu.org/qemu-10.1.0-rc1.tar.xz" \
  ">> /bin/sh sh -c ./configure" \
  ">> /usr/bin/make make -j12"

#define PACKAGE_ZLIB() \
  "^dev-libs/zlib https://github.com/madler/zlib.git" \
  ">> /bin/sh sh -c ./configure" \
  ">> /usr/bin/make make -j12"

#define PACKAGE_XZ_UTILS() \
  "^dev-libs/xz-utils https://github.com/tukaani-project/xz/releases/download/v5.8.1/xz-5.8.1.tar.gz" \
  ">> /bin/sh sh -c ./configure" \
  ">> /usr/bin/make make -j12"

#define PACKAGE_LIBPSL() \
  "^dev-libs/libpsl https://github.com/rockdaboot/libpsl/releases/download/0.21.5/libpsl-0.21.5.tar.gz" \
  ">> /bin/sh sh -c './configure --disable-runtime'" \
  ">> /usr/bin/make make -j12"

#define PACKAGE_LIBDEFLATE() \
  "^dev-libs/libdeflate https://github.com/ebiggers/libdeflate/archive/refs/tags/v1.24.tar.gz" \
  "+build" \
  ">> /usr/bin/cmake cmake -B build" \
  ">> /usr/bin/cmake cmake --build build"

#define PACKAGE_LIBARCHIVE() \
  "^dev-libs/libarchive https://github.com/libarchive/libarchive.git" \
  ">> /bin/sh sh -c build/autogen.sh" \
  ">> /bin/sh sh -c ./configure" \
  ">> /usr/bin/make make -j12"

#define PACKAGE_LIBGIT2() \
  "^dev-libs/libgit2 https://github.com/libgit2/libgit2/archive/refs/tags/v1.9.1.tar.gz" \
  "@build" \
  ">> /usr/bin/cmake cmake .. -DBUILD_SHARED_LIBS=OFF -DBUILD_TESTS=OFF -DLINK_WITH_STATIC_LIBRARIES=ON" \
  ">> /usr/bin/cmake cmake --build ."

#define PACKAGE_OPENSSL() \
  "^dev-libs/openssl https://github.com/openssl/openssl/releases/download/openssl-3.5.2/openssl-3.5.2.tar.gz" \
  ">> /bin/sh sh -c './Configure -static'" \
  ">> /usr/bin/make make -j12"

#define PACKAGE_NGHTTP2() \
  "^dev-libs/nghttp2 https://github.com/nghttp2/nghttp2/releases/download/v1.66.0/nghttp2-1.66.0.tar.gz" \
  ">> /bin/sh sh -c ./configure" \
  ">> /usr/bin/make make -j12"

#define PACKAGE_NGHTTP3() \
  "^dev-libs/nghttp3 https://github.com/ngtcp2/nghttp3/releases/download/v1.11.0/nghttp3-1.11.0.tar.gz" \
  ">> /bin/sh sh -c ./configure" \
  ">> /usr/bin/make make -j12"

#define PACKAGE_ZATHURA() \
  "^doc-viewer/zathura https://pwmt.org/projects/zathura/download/zathura-0.5.13.tar.xz" \
  "@build" \
  ">> /usr/bin/meson meson .." \
  ">> /usr/bin/ninja ninja"

#define PACKAGE_ZATHURA_CB() \
  "^doc-viewer/zathura-cb https://pwmt.org/projects/zathura-cb/download/zathura-cb-0.1.11.tar.xz" \
  "@build" \
  ">> /usr/bin/meson meson .." \
  ">> /usr/bin/ninja ninja"

#define PACKAGE_SPAM() \
  "^dev-system/spam https://codeberg.org/m4ya/spam.git" \
  ">> /usr/bin/cc cc nob.c -o nob" \
  ">> ./nob nob"

#endif // INSTRUCTIONS_H_INCLUDED
