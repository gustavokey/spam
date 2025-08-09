#ifndef DOWNLOAD_H_INCLUDED
#define DOWNLOAD_H_INCLUDED

#include "repositories.h"
#include <curl/curl.h>
#include "git2.h"

typedef enum URLType {
  URLTYPE_ARCHIVE,
  URLTYPE_GIT,
  URLTYPE_UNKNOWN,

  URLTYPE_COUNT = URLTYPE_UNKNOWN + 1,
} URLType;

string  pkgs_packages_path(void);
string  pkgs_repository_load(void);
void    pkgs_repository_unload(string repo);
string  pkgs_repository_find(string repo, i8 *name);
URLType pkgs_url_type(i8 *url);
i8*     pkgs_find_url(i8 *repo, i8 *pkg); // Returns the pointer to the matching package url
bool    pkgs_is_valid(i8 *repo, i8 *pkg); // TODO: better name
i32     pkgs_https_download(i8 *url, i8 *path);
RCode   pkgs_download(string repository, string homepath, i8 *filepath, i8 *pkg, u8 *type);

#endif // DOWNLOAD_H_INCLUDED
