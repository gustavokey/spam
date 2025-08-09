#ifndef DOWNLOAD_C_INCLUDED
#define DOWNLOAD_C_INCLUDED

string pkgs_packages_path(void)
{
  i8 *home = NULL;
  string path = {0};

  home = getenv("HOME");

  path = Str( fmt("%s/"PACKAGES_PATH, home) );

  mkd(path.ptr);

  SPAMLOG("spam", "pkgs_packages_path(void) = (string)%p", &path);

  return path;
}

string pkgs_repository_load(void)
{
  char *home = NULL;
  string repository = {0};

  home = getenv("HOME");

  repository = file_string( fmt("%s/"REPOSITORIES_PATH, home) );

  if (repository.ptr == NULL)
  {
    SPAMLOG("spam", "pkgs_repository_load(void) = (string){0}");
    return (string){ .ptr = NULL, .length = 0 };
  }

  SPAMLOG("spam", "pkgs_repository_load(void) = (string)%p", &repository);

  return repository;
}

void pkgs_repository_unload(string repo)
{
  string_free(repo);

  SPAMLOG("spam", "pkgs_repository_unload((string)) = (void)");

  return;
}

string pkgs_repository_find(string repo, i8 *name)
{
  string repository = {0};

  repository.ptr    = strstr(repo.ptr, name);
  repository.length = strlen(repository.ptr);

  SPAMLOG("spam", "pkgs_repository_find((string )%p, \"%s\") = (string)%p", &repo, name, &repository);

  return repository;
}

URLType pkgs_url_type(i8 *url)
{
  i8 *pURL = NULL;

  if (url == NULL)
  {
    SPAMLOG("spam", "pkgs_url_type((i8 *)NULL) = %d", URLTYPE_UNKNOWN);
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

  SPAMLOG("spam", "pkgs_url_type(%p) = %d", url, URLTYPE_ARCHIVE);

  return URLTYPE_ARCHIVE;
}

i8 *pkgs_find_url(i8 *repository, i8 *pkg)
{
  i8 *pkg_begin       = NULL;
  i8 *repository_begin      = NULL;
  i8 *url             = NULL;

  if (pkg == NULL)
  {
    SPAMLOG("spam", "pkgs_find_url(%p, (i8 *)NULL) = \"?unknown?\"", repository);
    return "?unknown?";
  }

  pkg_begin = pkg;
  repository_begin = repository;

  while (*repository != '\0')
  {
    if (*repository == '^')
    {
      ++repository;

      while (*repository == *pkg)
      {
        ++pkg;
        ++repository;
      }

      if (*pkg == '\0' && *repository == ' ')
      {
        ++repository;
        url = repository;
        pkg = pkg_begin;
        repository = repository_begin;
        SPAMLOG("spam", "pkgs_find_url(%p, \"%s\") = (i8 *)%p", repository_begin, pkg_begin, repository);
        return url;
      }

      pkg = pkg_begin;
    }

    ++repository;
  }

  repository = repository_begin;

  (void)repository_begin; // pesky unused warning

  SPAMLOG("spam", "pkgs_find_url(%p, \"%s\") = \"?unknown?\"", repository, pkg);

  return "?unknown?";
}

bool pkgs_is_valid(i8 *repo, i8 *pkg) // TODO: better name
{
  i8 *pkg_begin = NULL;
  i8 *cursor    = NULL;

  if (pkg == NULL)
  {
    SPAMLOG("spam", "pkgs_is_valid(%p, (i8 *)NULL) = false", repo);
    return false;
  }

  pkg_begin = pkg;
  cursor = repo;

  while (*cursor != '\0')
  {
    if (*cursor == '^')
    {
      ++cursor;

      while (*cursor == *pkg)
      {
        ++pkg;
        ++cursor;
      }

      if (*pkg == '\0' && *cursor == ' ')
      {
        pkg = pkg_begin;
        SPAMLOG("spam", "pkgs_is_valid(%p, \"%s\") = true", repo, pkg_begin);
        return true;
      }

      pkg = pkg_begin;
    }

    ++cursor;
  }

  SPAMLOG("spam", "pkgs_is_valid(%p, \"%s\") = false", repo, pkg);

  return false;
}

i32 pkgs_git_clone(i8 *url, i8 *path)
{
  i32 rc = 0;
  git_repository *repo         = NULL;
  git_clone_options clone_opts = {0};
  progress_data d              = {0};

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

  rc = git_clone(&repo, url, path, &clone_opts);

  SPAMLOG("libgit2", "git_clone((git_repository **)%p, \"%s\", \"%s\", (git_clone_options *)%p) = %d", &repo, url, path, &clone_opts, rc);

  if (rc != 0)
    return rc;

  git_libgit2_shutdown();

  SPAMLOG("libgit2", "git_libgit2_shutdown() = (void)");

  if (repo != NULL)
    git_repository_free(repo);

  SPAMLOG("libgit2", "git_repository_free((git_repository *)%p) = (void)", repo);

  SPAMLOG("spam", "pkgs_git_clone(\"%s\", \"%s\") = %d", url, path, rc);

  return rc;
}

i32 pkgs_https_download(i8 *url, i8 *path)
{
  i32 rc = 0;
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
    return rc;
  }
  SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_URL, \"%s\") = %d", handle, url, rc);

  rc = curl_easy_setopt(handle, CURLOPT_WRITEDATA, f);
  if (rc != CURLE_OK)
  {
    SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_WRITEDATA, (void *)%p) = %d", handle, f, rc);
    return rc;
  }
  SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_WRITEDATA, f) = %d", handle, rc);

  rc = curl_easy_setopt(handle, CURLOPT_FOLLOWLOCATION, 1);
  if (rc != CURLE_OK)
  {
    SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_FOLLOWLOCATION, 1) = %d", handle, rc);
    return rc;
  }
  SPAMLOG("libCURL", "curl_easy_setopt((void *)%p, CURLOPT_FOLLOWLOCATION, 1) = %d", handle, rc);

  rc = curl_easy_perform(handle);
  if (rc != CURLE_OK) 
  {
    SPAMLOG("libCURL", "curl_easy_perform((void *)%p) = %d", handle, rc);
    return rc;
  }
  SPAMLOG("libCURL", "curl_easy_perform((void *)%p) = %d", handle, rc);

  if (file_size(path) <= 0)
  {
    rc = RC_CURL_EMPTY_FILE;
    SPAMLOG("libCURL", "curl_easy_perform((void *)%p) = %d", handle, rc);
    return rc;
  }

  fclose(f);

  SPAMLOG("spam", "pkgs_https_download(\"%s\", \"%s\") = 0", url, path);

  return 0;
}

RCode pkgs_download(string repository, string homepath, i8 *filepath, i8 *pkg, u8 *type)
{
  i8 rc       = 0;
  i8 *pkgname = NULL;
  i8 *pURL    = NULL;
  i8 *pURLend = NULL;

  if (homepath.length >= FILEPATH_BUFFER + NAME_BUFFER - 4)
    return RC_BUFFER_OVERFLOW;

  pURL = pkgs_find_url(repository.ptr, pkg); // Retrieve ptr at the beginning of package url

  if (strcmp(pURL, "?unknown?") == 0)
  {
    SPAMLOG("spam", "pkgs_download((string)%p, (string)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &repository, &homepath, filepath, pkg, *type);
    return RC_URL_UNKNOWN;
  }

  pURLend = strcreplace(pURL, '"', '\0');

  if (pURLend == NULL)
  {
    SPAMLOG("spam", "pkgs_download((string)%p, (string)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &repository, &homepath, filepath, pkg, *type);
    return RC_URL_UNKNOWN;
  }

  *type = pkgs_url_type(pURL);

  pkgname = strrchr(pkg, '/') + 1;

  // @Note appending... '$HOME/.local/share/spam/packages' -> '$HOME/.local/share/spam/packages/pkgname'
  memcpy(filepath, homepath.ptr, sizeof(i8) * (homepath.length + 1));
  *(filepath + homepath.length) = '/'; // @Note make sure to end with '/'
  *(filepath + homepath.length + 1) = '\0';
  memcpy(filepath + homepath.length + 1, pkgname, sizeof(i8) * (strlen(pkgname) + 1));

  switch(*type)
  {
    case URLTYPE_UNKNOWN:
    {
      SPAMLOG("spam", "pkgs_download((string)%p, (string)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &repository, &homepath, filepath, pkg, *type);
      return false;
    } break;
    case URLTYPE_GIT:
    {
      pkgs_git_clone(pURL, filepath);
    } break;
    case URLTYPE_ARCHIVE:
    {
      //(pURLend - 6); // '.tar.*z\0'
                       //          ^ << x7
      memcpy(filepath + strlen(filepath), (pURLend - 7), sizeof(i8) * 8);
      rc = pkgs_https_download(pURL, filepath);
      if (rc != CURLE_OK)
        return rc;
    } break;
    default:
    {
      SPAMLOG("spam", "pkgs_download((string)%p, (string)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &repository, &homepath, filepath, pkg, *type);
      return RC_UNKNOWN_ERROR;
    } break;
  }

  *pURLend = '"';

  SPAMLOG("spam", "pkgs_download((string)%p, (string)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &repository, &homepath, filepath, pkg, *type);

  return RC_SUCCESS;
}

#endif // DOWNLOAD_C_INCLUDED
