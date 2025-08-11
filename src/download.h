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

URLType download_url_type(i8 *url);
i8*     download_get_url_ptr(i8 *instructions, i8 *pkg); // Returns the pointer to the matching package url
bool    download_url_find(i8 *instructions, i8 *pkg);
i32     download_git_clone(i8 *url, i8 *path);
i32     download_curl_https(i8 *url, i8 *path);
RCode   download_package(btrC_String instructions, btrC_String homepath, i8 *filepath, i8 *pkg, u8 *type);

#endif // DOWNLOAD_H_INCLUDED
