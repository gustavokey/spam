#ifndef DOWNLOAD_C_INCLUDED
#define DOWNLOAD_C_INCLUDED

string pkgs_repo_load(i8 *repo)
{
  string repository = {0};

  repository = file_string(repo);

  if (repository.ptr == NULL)
  {
    SPAMLOG("spam", "pkgs_repo_load((i8 *)%p) = (string){0}", repo);
    repository = (string){ .ptr = "null", .length = 5 };
    return repository;
  }

  SPAMLOG("spam", "pkgs_repo_load((i8 *)%p) = (string)%p", repo, &repository);

  return repository;
}

void pkgs_repo_unload(string repo)
{
  free_string(repo);

  SPAMLOG("spam", "pkgs_repo_unload((string)) = (void)");

  return;
}

string pkgs_repo_find(string repo, i8 *name)
{
  string repository = {0};

  repository.ptr    = strstr(repo.ptr, name);
  repository.length = strlen(repository.ptr);

  SPAMLOG("spam", "pkgs_repo_find((string )%p, \"%s\") = (string)%p", &repo, name, &repository);

  return repository;
}

URLType pkgs_url_type(i8 *url, i64 size)
{
  if (url == NULL)
  {
    SPAMLOG("spam", "pkgs_url_type((i8 *)NULL) = %d", URLTYPE_UNKNOWN);
    return URLTYPE_UNKNOWN;
  }

  if (*(url + 0) == 'g' &&
      *(url + 1) == 'i' &&
      *(url + 2) == 't')
  {
    return URLTYPE_GIT;
  }

  url += size;

  if (*(url - 4) == '.' &&
      *(url - 3) == 'g' &&
      *(url - 2) == 'i' &&
      *(url - 1) == 't')
  {
    url -= size;

    return URLTYPE_GIT;
  }

  url -= size;

  SPAMLOG("spam", "pkgs_url_type(%p) = %d", url, URLTYPE_HTTPS);

  return URLTYPE_HTTPS;
}

i8 *pkgs_get_url(i8 *repo, i8 *pkg)
{
  bool ispkg          = true;
  i8 *pkg_begin       = NULL;
  i8 *repo_begin      = NULL;
  i8 *url             = NULL;
  i64 pkg_length      = 0;
  i64 repo_pkg_length = 0;

  if (pkg == NULL)
  {
    SPAMLOG("spam", "pkgs_get_url(%p, (i8 *)NULL) = \"?unknown?\"", repo);
    return "?unknown?";
  }

  pkg_begin = pkg;
  repo_begin = repo;

  pkg_length = strlen(pkg);

  while (*repo != '\0')
  {
    if (*repo == '^')
    {
      ++repo;

      repo_pkg_length = strcindex(repo, ' ');

      if (repo_pkg_length != pkg_length)
      {
        repo += repo_pkg_length + 1;
      }
      else
      {
        while (*repo != ' ' && ispkg)
        {
          ispkg = *repo == *pkg ? true : false;

          ++pkg;
          ++repo;
        }

        pkg = pkg_begin;

        if (ispkg)
        {
          ++repo;
          url = repo;
          repo = repo_begin;
          SPAMLOG("spam", "pkgs_get_url(%p, \"%s\") = (i8 *)%p", repo_begin, pkg_begin, repo);
          return url;
        }
      }

      ispkg = true;
    }

    ++repo;
  }

  repo = repo_begin;

  (void)repo_begin; // pesky unused warning

  SPAMLOG("spam", "pkgs_get_url(%p, \"%s\") = \"?unknown?\"", repo, pkg);

  return "?unknown?";
}

i8 *pkgs_repo_spam_path(void)
{
  i8 *home = NULL;
  i8 *path = NULL;

  home = getenv("HOME");

  path = fmt("%s/"PACKAGES_PATH, home);

  mkd(path);

  SPAMLOG("spam", "pkgs_repo_spam_path(void) = \"%s\"", path);

  return path;
}

i8 *pkgs_append_url_filename(i8 *dst, i8 *url, i64 urlsize)
{
  i8 *url_begin = NULL;
  i8 *dst_begin = NULL;

  if (url == NULL)
  {
    SPAMLOG("spam", "pkgs_append_url_filename((i8 *)%p, \"%s\", %ld)", dst, url, urlsize);
    return "?null?";
  }

  url_begin = url;
  dst_begin = dst;

  url += urlsize - 1;

  while (*url != '/')  { --url; }
  while (*dst != '\0') { ++dst; }

  ++url;

  if (*dst != '/') *dst = '/';

  ++dst;

  while (*url != '\0')
  {
    *dst = *url;

    *(dst + 1) = '\0';

    ++url;
    ++dst;
  }

  url = url_begin;
  dst = dst_begin;

  SPAMLOG("spam", "pkgs_append_url_filename((i8 *)%p, \"%s\", %ld) = (i8 *)%p", dst, url, urlsize, dst);

  return dst;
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

u8 pkgs_download(i8 *filepath, string path, string repo, i8 *pkg, u8 *type)
{
  i8 rc       = 0;
  i64 szURL   = 0;
  i8 *pURL    = NULL;
  i8 *pURLend = NULL;

  if (path.length >= FILEPATH_BUFFER + PACKAGE_NAME_BUFFER - 4)
    return RC_BUFFER_OVERFLOW;

  pURL = pkgs_get_url(repo.ptr, pkg); // Retrieve ptr at the beginning of package url

  if (strcmp(pURL, "?unknown?") == 0)
  {
    SPAMLOG("spam", "pkgs_download((string)%p, (string)%p, \"%s\", %d) = RC_URL_UNKNOWN", &path, &repo, pkg, *type);
    return RC_URL_UNKNOWN;
  }

  pURLend = strcreplace(pURL, '"', '\0');

  szURL = pURLend - pURL;

  if (szURL <= 0)
  {
    SPAMLOG("spam", "pkgs_download((string)%p, (string)%p, \"%s\", %d) = RC_URL_UNKNOWN_SIZE", &path, &repo, pkg, *type);
    return RC_URL_UNKNOWN_SIZE;
  }

  *type = pkgs_url_type(pURL, szURL);

  memcpy(filepath, path.ptr, path.length); // '$HOME/.local/spam/packages'

  pkgs_append_url_filename(filepath, pURL, szURL);

  if (pURLend == NULL)
  {
    SPAMLOG("spam", "pkgs_download(\"%s\", (string)%p, (string)%p, \"%s\", %d) = RC_URL_UNKNOWN", filepath, &path, &repo, pkg, *type);
    return RC_URL_UNKNOWN;
  }

  switch(*type)
  {
    case URLTYPE_UNKNOWN:
      SPAMLOG("spam", "pkgs_download((string)%p, (string)%p, \"%s\", %d) = RC_URL_UNKNOWN", &path, &repo, pkg, *type);
      return false;
    case URLTYPE_GIT:
      strnoext(filepath); // filepath - '.git'

      pkgs_git_clone(pURL, filepath);

      break;
    case URLTYPE_HTTPS:
      rc = pkgs_https_download(pURL, filepath);

      if (rc != CURLE_OK)
        return rc;

      break;
    default:
      SPAMLOG("spam", "pkgs_download((string)%p, (string)%p, \"%s\", %d) = RC_UNKNOWN_ERROR", &path, &repo, pkg, *type);
      return RC_UNKNOWN_ERROR;
      break;
  }

  *pURLend = '"';

  SPAMLOG("spam", "pkgs_download(\"%s\", (string *)%p, (string *)%p, \"%s\", %d) = RC_SUCCESS", filepath, &path, &repo, pkg, *type);

  return RC_SUCCESS;
}

#endif // DOWNLOAD_C_INCLUDED
