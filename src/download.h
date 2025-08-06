#ifndef DOWNLOAD_H_INCLUDED
#define DOWNLOAD_H_INCLUDED

#include "repositories.h"
#include <curl/curl.h>
#include "git2.h"

typedef enum URLType {
  URLTYPE_HTTPS,
  URLTYPE_GIT,
  URLTYPE_UNKNOWN,

  URLTYPE_COUNT = URLTYPE_UNKNOWN + 1,
} URLType;

string  pkgs_repo_load(i8 *repo);
void    pkgs_repo_unload(string repo);
string  pkgs_repo_find(string repo, i8 *name);
URLType pkgs_url_type(i8 *url, i64 size);
i8      *pkgs_repo_spam_path(void);
i8      *pkgs_append_url_filename(i8 *dst, i8 *url, i64 urlsize);
i8      *pkgs_find_url(i8 *repo, i8 *pkg); // Returns the pointer to the matching package url
i32     pkgs_https_download(i8 *url, i8 *path);
RCode   pkgs_download(i8 *filepath, string path, string repo, i8 *pkg, u8 *type);

#endif // DOWNLOAD_H_INCLUDED
