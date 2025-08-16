#ifndef DOWNLOAD_C_INCLUDED
#define DOWNLOAD_C_INCLUDED

URLType download_get_url_type(s8 *url)
{
  s8 *pURL = NULL;

  if (url == NULL)
  {
    SPAMLOG("spam", "download_get_url_type((s8 *)NULL) = %d", URLTYPE_UNKNOWN);
    return URLTYPE_UNKNOWN;
  }

  pURL = url;

  while (*pURL != '\0')
    ++pURL;

  if (*(pURL - 4) == '.' &&
      *(pURL - 3) == 'g' &&
      *(pURL - 2) == 'i' &&
      *(pURL - 1) == 't')
  {
    return URLTYPE_GIT;
  }

  SPAMLOG("spam", "download_get_url_type(%p) = %d", url, URLTYPE_ARCHIVE);

  return URLTYPE_ARCHIVE;
}

s8 *download_get_url_ptr(s8 *instructions, s8 *pkg)
{
  s8 *found = NULL;

  if (pkg == NULL)
  {
    SPAMLOG("spam", "download_get_url_ptr(%p, (s8 *)NULL) = \"?unknown?\"", instructions);
    return "?unknown?";
  }

  found = find_package(instructions, pkg);

  if (!found)
  {
    SPAMLOG("spam", "download_get_url_ptr(%p, \"%s\") = NULL", instructions, pkg);
    return NULL;
  }

  found = strchr(found, ' ') + 1;

  SPAMLOG("spam", "download_get_url_ptr(%p, \"%s\") = (s8 *)%p", instructions, pkg, found);

  return found;
}

bool download_url_find(s8 *instructions, s8 *pkg)
{
  s8 *pkg_begin = NULL;
  s8 *url       = NULL;

  if (pkg == NULL)
  {
    SPAMLOG("spam", "download_url_find(%p, (s8 *)NULL) = false", instructions);
    return false;
  }

  pkg_begin = pkg;
  url = instructions;

  while (*url != '\0')
  {
    if (*url == '^')
    {
      ++url;

      while (*url == *pkg)
      {
        ++pkg;
        ++url;
      }

      if (*pkg == '\0' && *url == ' ')
      {
        pkg = pkg_begin;
        SPAMLOG("spam", "download_url_find(%p, \"%s\") = true", instructions, pkg_begin);
        return true;
      }

      pkg = pkg_begin;
    }

    ++url;
  }

  SPAMLOG("spam", "download_url_find(%p, \"%s\") = false", instructions, pkg);

  return false;
}

s32 download_git_clone(s8 *url, s8 *path)
{
  s32 rc = 0;
  git_repository *repo         = NULL;
  git_clone_options clone_opts = {0};
  progress_data d              = {0};
  const git_error *err               = NULL;

  git_libgit2_init();

  SPAMLOG("libgit2", "git_libgit2_init() = (void)");

  clone_opts.version                                = GIT_CLONE_OPTIONS_VERSION;
	 clone_opts.checkout_opts.version                  = GIT_CHECKOUT_OPTIONS_VERSION;
  clone_opts.checkout_opts.checkout_strategy        = GIT_CHECKOUT_SAFE;
  clone_opts.checkout_opts.progress_cb              = clone_checkout_progress;
  clone_opts.checkout_opts.progress_payload         = &d;
	 clone_opts.fetch_opts                             = (git_fetch_options) GIT_FETCH_OPTIONS_INIT; // TODO: initialize each field
	 clone_opts.fetch_opts.depth                       = 1;
  clone_opts.fetch_opts.callbacks.transfer_progress = clone_fetch_progress;
  clone_opts.fetch_opts.callbacks.payload           = &d;

  git_libgit2_opts(GIT_OPT_SET_SSL_CERT_LOCATIONS, NULL, "/etc/ssl/certs"); // @TODO: remove hardcoded path

  rc = git_clone(&repo, url, path, &clone_opts);

  SPAMLOG("libgit2", "git_clone((git_repository **)%p, \"%s\", \"%s\", (git_clone_options *)%p) = %d", &repo, url, path, &clone_opts, rc);

  switch (rc)
  {
    case 0: {
    } break;
    case -4: {
      SPAMLOG("libgit2", "Directory '%s' already exists", path);
      return RC_SUCCESS;
    } break;
    default: {
      err = giterr_last();
      SPAMERROR("libgit2", "Failed to clone: %s", err->message);
      return RC_LIBGIT2_ERROR;
    } break;
  }

  git_libgit2_shutdown();

  SPAMLOG("libgit2", "git_libgit2_shutdown() = (void)");

  if (repo != NULL)
    git_repository_free(repo);

  SPAMLOG("libgit2", "git_repository_free((git_repository *)%p) = (void)", repo);

  SPAMLOG("spam", "download_git_clone(\"%s\", \"%s\") = %d", url, path, rc);

  return RC_SUCCESS;
}

s32 download_curl_https(s8 *url, s8 *path)
{
  s32 rc = 0;
  FILE *f = NULL;
  CURL *handle = NULL;

  f = fopen(path, "wb");

  if (f == NULL)
    return -1;

  handle = curl_easy_init();
  if (handle == NULL)
  {
    SPAMLOG("libCURL", "curl_easy_init() = NULL");
    return -2;
  }
  SPAMLOG("libCURL", "curl_easy_init() = (void *)%p", handle);

  rc = curl_easy_setopt(handle, CURLOPT_URL, url);
  if (rc != CURLE_OK) 
  {
    SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_URL, \"%s\") = %d", handle, url, rc);
    return RC_CURL_ERROR;
  }
  SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_URL, \"%s\") = %d", handle, url, rc);

  rc = curl_easy_setopt(handle, CURLOPT_WRITEDATA, f);
  if (rc != CURLE_OK)
  {
    SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_WRITEDATA, (void *)%p) = %d", handle, f, rc);
    return RC_CURL_ERROR;
  }
  SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_WRITEDATA, f) = %d", handle, rc);

  rc = curl_easy_setopt(handle, CURLOPT_FOLLOWLOCATION, 1);
  if (rc != CURLE_OK)
  {
    SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_FOLLOWLOCATION, 1) = %d", handle, rc);
    return RC_CURL_ERROR;
  }
  SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_FOLLOWLOCATION, 1) = %d", handle, rc);

  rc = curl_easy_perform(handle);
  if (rc != CURLE_OK) 
  {
    SPAMLOG("libCURL", "curl_easy_perform((void *)%p) = %d", handle, rc);
    return RC_CURL_ERROR;
  }
  SPAMLOG("libCURL", "curl_easy_perform((void *)%p) = %d", handle, rc);

  if (file_size(path) <= 0)
  {
    SPAMLOG("libCURL", "curl_easy_perform((void *)%p) = %d", handle, rc);
    return RC_CURL_EMPTY_FILE;
  }

  fclose(f);

  SPAMLOG("spam", "download_curl_https(\"%s\", \"%s\") = 0", url, path);

  return RC_SUCCESS;
}

RCode download_package(btrC_String instructions, btrC_String homepath, s8 *filepath, s8 *pkg, u8 *type)
{
  s8 rc       = 0;
  s8 *pkgname = NULL;
  s8 *pURL    = NULL;
  s8 *pURLend = NULL;

  if (homepath.length >= FILEPATH_BUFFER + NAME_BUFFER - 4)
    return RC_BUFFER_OVERFLOW;

  pURL = download_get_url_ptr(instructions.ptr, pkg);

  if (!pURL)
  {
    SPAMLOG("spam", "download_package((btrC_String)%p, (btrC_String)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &instructions, &homepath, filepath, pkg, *type);
    return RC_URL_UNKNOWN;
  }

  pURLend = strcreplace(pURL, '"', '\0');

  if (pURLend == NULL)
  {
    SPAMLOG("spam", "download_package((btrC_String)%p, (btrC_String)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &instructions, &homepath, filepath, pkg, *type);
    return RC_URL_UNKNOWN;
  }

  *type = download_get_url_type(pURL);

  pkgname = strrchr(pkg, '/') + 1;

  // @Note appending... '$HOME/.local/share/spam/packages' -> '$HOME/.local/share/spam/packages/pkgname'
  memcpy(filepath, homepath.ptr, sizeof(s8) * (homepath.length + 1));
  *(filepath + homepath.length) = '/'; // @Note make sure to end with '/'
  *(filepath + homepath.length + 1) = '\0';
  memcpy(filepath + homepath.length + 1, pkgname, sizeof(s8) * (strlen(pkgname) + 1));

  switch(*type)
  {
    case URLTYPE_UNKNOWN:
    {
      SPAMLOG("spam", "download_package((btrC_String)%p, (btrC_String)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &instructions, &homepath, filepath, pkg, *type);
      return false;
    } break;
    case URLTYPE_GIT:
    {
      rc = download_git_clone(pURL, filepath);
    } break;
    case URLTYPE_ARCHIVE:
    {
      //(pURLend - 6); // '.tar.*z\0'
                       //          ^ << x7
      memcpy(filepath + strlen(filepath), (pURLend - 7), sizeof(s8) * 8);
      rc = download_curl_https(pURL, filepath);
    } break;
    default:
    {
      SPAMLOG("spam", "download_package((btrC_String)%p, (btrC_String)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &instructions, &homepath, filepath, pkg, *type);
      return RC_UNKNOWN_ERROR;
    } break;
  }

  *pURLend = '"';

  SPAMLOG("spam", "download_package((btrC_String)%p, (btrC_String)%p, (i8*)%p, \"%s\", %d) = %s", &instructions, &homepath, filepath, pkg, *type, rcodes[rc]);

  return rc;
}

#endif // DOWNLOAD_C_INCLUDED
