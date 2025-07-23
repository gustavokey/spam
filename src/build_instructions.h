#ifndef INSTRUCTIONS_H_INCLUDED
#define INSTRUCTIONS_H_INCLUDED

#define BAZ_BAR_FOO() "@baz-bar/foo"  \
                      ":build/release"\
                      "^cmake .."     \
                      "^make"

#define DEV_NETWORK_CURL() "@dev-network/curl"\
                           "^configure"       \
                           "^make"

#define TEXT_EDITOR_KAKOUNE() "@text-editor/kakoune"\
                              "!dev-network/curl"   \
                              "^make"               \
                              "^-j12"

#endif // INSTRUCTIONS_H_INCLUDED
