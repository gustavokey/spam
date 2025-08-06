#ifndef INSTRUCTIONS_H_INCLUDED
#define INSTRUCTIONS_H_INCLUDED

#define BAZ_BAR_FOO()      "^baz-bar/foo"                      \
                           "!dev-util/urmom"                   \
                           "+build/release"                    \
                           ">> /bin/sh sh -c build/autogen.sh" \
                           ">> /bin/sh sh -c configure"        \
                           ">> /usr/bin/meson meson"           \
                           ">> /usr/bin/ninja ninja"           \
                           ">> /usr/bin/cmake cmake .."

#define BUILD_TINYCC()     "^dev-compiler/tinycc"    \
                           ">> /bin/sh -c configure" \
                           ">> /usr/bin/make make -j12"

#define BUILD_RAYLIB()     "^dev-games/raylib" \
                           ":src"              \
                           ">> /usr/bin/make make -j12 GLFW_LINUX_ENABLE_WAYLAND=TRUE GLFW_LINUX_ENABLE_X11=FALSE PLATFORM=PLATFORM_DESKTOP"

#define BUILD_QEMU()       "^dev-os/qemu"            \
                           ">> /bin/sh sh configure" \
                           ">> /usr/bin/make make -j12"

#define BUILD_CURL()       "^dev-network/curl"                             \
                           ">> /bin/sh sh -c './configure --with-openssl'" \
                           ">> /usr/bin/make make -j12"

#define BUILD_LIBARCHIVE() "^dev-archive/libarchive"           \
                           ">> /bin/sh sh -c build/autogen.sh" \
                           ">> /bin/sh sh -c configure"        \
                           ">> /usr/bin/make make -j12"

#define BUILD_KAKOUNE()    "^text-editor/kakoune" \
                           ">> /usr/bin/make make -j12"

#define BUILD_LIBTORRENT() "^dev-network/libtorrent" \
                           "@build"                  \
                           ">> /usr/bin/cmake cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=14 -G Ninja .. -Dstatic_runtime=ON -DBUILD_SHARED_LIBS=OFF" \
                           ">> /usr/bin/ninja ninja"

#define BUILD_LIBDEFLATE() "^dev-archive/libdeflate"   \
                           "+build"                    \
                           ">> /usr/bin/cmake cmake ." \
                           ">> /usr/bin/cmake cmake --build ."

#endif // INSTRUCTIONS_H_INCLUDED
