#ifndef DOWNLOAD_H_INCLUDED
#define DOWNLOAD_H_INCLUDED

#include <curl/curl.h>
#include "git2.h"

typedef enum URLType {
  URLTYPE_ARCHIVE,
  URLTYPE_GIT,
  URLTYPE_UNKNOWN,

  URLTYPE_COUNT = URLTYPE_UNKNOWN + 1,
} URLType;

URLType download_url_type(s8 *url);
s8*     download_get_url_ptr(s8 *instructions, s8 *pkg); // Returns the pointer to the matching package url
bool    download_url_find(s8 *instructions, s8 *pkg);
s32     download_git_clone(s8 *url, s8 *path);
s32     download_curl_https(s8 *url, s8 *path);
RCode   download_package(btrC_String instructions, btrC_String homepath, s8 *filepath, s8 *pkg, u8 *type);

#endif // DOWNLOAD_H_INCLUDED
