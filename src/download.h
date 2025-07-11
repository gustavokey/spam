#ifndef DOWNLOAD_H_INCLUDED
#define DOWNLOAD_H_INCLUDED

#include <curl/curl.h>
#include "git2.h"

i32 https_download(i8 *url, i8 *path);

#endif // DOWNLOAD_H_INCLUDED
