#ifndef CLONE_C_INCLUDED
#define CLONE_C_INCLUDED

intern inline void clone_git_progress_stdout(const progress_data *pd)
{
  bool network_done  = false;
  bool index_done    = false;
  bool checkout_done = false;
  u64 kbytes = 0;

  network_done  = pd->fetch_progress.received_objects == pd->fetch_progress.total_objects ? true : false;
  index_done    = pd->fetch_progress.indexed_objects == pd->fetch_progress.total_objects ? true : false;
  checkout_done = (pd->completed_steps ^ pd->total_steps) == 0 && pd->completed_steps != 0 ? true : false;

  kbytes = pd->fetch_progress.received_bytes >> 10;

  if (network_done && index_done && checkout_done)
  {
    SPAMLOG( "libgit2", "info: [ net (%4zu kb, %5u/%5u) | idx (%5u/%5u) | chk (%4zu /%4zu) ]",
             kbytes,
             pd->fetch_progress.received_objects, pd->fetch_progress.total_objects,
             pd->fetch_progress.indexed_objects, pd->fetch_progress.total_objects,
             pd->completed_steps, pd->total_steps );
    SPAMLOG( "libgit2", "info: [ net (%4zu kb, %5u/%5u) | idx (%5u/%5u) | chk (%4zu /%4zu) ]",
             kbytes,
             pd->fetch_progress.received_objects, pd->fetch_progress.total_objects,
             pd->fetch_progress.indexed_objects, pd->fetch_progress.total_objects,
             pd->completed_steps, pd->total_steps );
    SPAMLOG( "libgit2", "info: [ net (%4zu kb, %5u/%5u) | idx (%5u/%5u) | chk (%4zu /%4zu) ]",
             kbytes,
             pd->fetch_progress.received_objects, pd->fetch_progress.total_objects,
             pd->fetch_progress.indexed_objects, pd->fetch_progress.total_objects,
             pd->completed_steps, pd->total_steps );

    SPAMLOG("libgit2", "clone_git_progress_stdout((progress_data *)%p) = (void)", pd);
  }

  return;
}

intern inline s32 clone_git_fetch_progress(const git_indexer_progress *stats, void *payload)
{
  progress_data *pd = (progress_data*)payload;

  pd->fetch_progress = *stats;

  clone_git_progress_stdout(pd);

  return 0;
}

intern inline void clone_git_checkout_progress(const s8 *path, u64 current, u64 total, void *payload)
{
  progress_data *pd = NULL;

  pd = (progress_data*)payload;

  pd->completed_steps = current;
  pd->total_steps = total;
  pd->path = path;

  clone_git_progress_stdout(pd);

  if ( (pd->completed_steps ^ pd->total_steps) == 0 )
    SPAMLOG("libgit2", "clone_git_checkout_progress(\"%s\", %ld, %ld, (void *)%p) = (void)", path, current, total, payload);

  return;
}

extern inline s32 clone_git_repository(s8 *url, s8 *path)
{
  RCode rc = 0;
  git_repository *repo         = NULL;
  git_clone_options clone_opts = {0};
  progress_data d              = {0};
  const git_error *err               = NULL;

  SPAMLOG("spam", "clone_git_repository(\"%s\", \"%s\")", url, path);

  git_libgit2_init();

  SPAMLOG("libgit2", "git_libgit2_init() = (void)");

  clone_opts.version                                = GIT_CLONE_OPTIONS_VERSION;
	 clone_opts.checkout_opts.version                  = GIT_CHECKOUT_OPTIONS_VERSION;
  clone_opts.checkout_opts.checkout_strategy        = GIT_CHECKOUT_SAFE;
  clone_opts.checkout_opts.progress_cb              = clone_git_checkout_progress;
  clone_opts.checkout_opts.progress_payload         = &d;
	 clone_opts.fetch_opts                             = (git_fetch_options) GIT_FETCH_OPTIONS_INIT;
	 clone_opts.fetch_opts.depth                       = 1;
  clone_opts.fetch_opts.callbacks.transfer_progress = clone_git_fetch_progress;
  clone_opts.fetch_opts.callbacks.payload           = &d;

  git_libgit2_opts(GIT_OPT_SET_SSL_CERT_LOCATIONS, NULL, "/etc/ssl/certs");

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

  SPAMLOG("spam", "clone_git_repository(\"%s\", \"%s\") = RC_SUCCESS", url, path);

  return RC_SUCCESS;
}

#endif // CLONE_C_INCLUDED
