#ifndef INSTRUCTIONS_H_INCLUDED
#define INSTRUCTIONS_H_INCLUDED

// foo

// changedir ( HOME"/foo" ); <- always
// mkd ( "./build/release" );
// cmd ( "cmake .." );
// cmd ( "make" );

#define BAZ_BAR_FOO() "@baz-bar/foo"  \
                      ":build/release"\
                      "^cmake .."     \
                      "^make"

// curl

// changedir ( HOME"/curl" ); <- always
// cmd ( "configure" );
// cmd ( "make" );

#define DEV_NETWORK_CURL() "@dev-network/curl"\
                           "^configure"       \
                           "^make"

#define TEXT_EDITOR_KAKOUNE() "@text-editor/kakoune"\
                              "^make"               \
                              "^-j12"

#endif // INSTRUCTIONS_H_INCLUDED
