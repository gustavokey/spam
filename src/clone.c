#ifndef CLONE_C_INCLUDED
#define CLONE_C_INCLUDED

intern inline void clone_progress_stdout(const progress_data *pd)
{
  static u8 log = 1;

  bool network_done  = false;
  bool index_done    = false;
  bool checkout_done = false;

  u64 kBytes = 0;

  network_done  = pd->fetch_progress.received_objects == pd->fetch_progress.total_objects ? true : false;
  index_done    = pd->fetch_progress.indexed_objects == pd->fetch_progress.total_objects ? true : false;
  checkout_done = (pd->completed_steps ^ pd->total_steps) == 0 && pd->completed_steps != 0 ? true : false;

  kBytes = pd->fetch_progress.received_bytes >> 10;

  if (network_done && log == 1)
  {
    SPAMLOG( "libgit2", "info: [ net (%4zu kb, %5u/%5u) | idx (%5u/%5u) | chk (%4zu /%4zu) ]",
             kBytes,
             pd->fetch_progress.received_objects, pd->fetch_progress.total_objects,
             pd->fetch_progress.indexed_objects, pd->fetch_progress.total_objects,
             pd->completed_steps, pd->total_steps );

    ++log;
  }

  if (index_done && log == 2)
  {
    SPAMLOG( "libgit2", "info: [ net (%4zu kb, %5u/%5u) | idx (%5u/%5u) | chk (%4zu /%4zu) ]",
             kBytes,
             pd->fetch_progress.received_objects, pd->fetch_progress.total_objects,
             pd->fetch_progress.indexed_objects, pd->fetch_progress.total_objects,
             pd->completed_steps, pd->total_steps );

    ++log;
  }

  if (checkout_done && log == 3)
  {
    SPAMLOG( "libgit2", "info: [ net (%4zu kb, %5u/%5u) | idx (%5u/%5u) | chk (%4zu /%4zu) ]",
             kBytes,
             pd->fetch_progress.received_objects, pd->fetch_progress.total_objects,
             pd->fetch_progress.indexed_objects, pd->fetch_progress.total_objects,
             pd->completed_steps, pd->total_steps );

    ++log;
  }

  if (log == 4)
  {
    SPAMLOG("libgit2", "clone_progress_stdout((progress_data *)%p) = (void)", pd);
    log = 0;
  }

  return;
}

intern inline s32 clone_fetch_progress(const git_indexer_progress *stats, void *payload)
{
  static bool log = true;

  progress_data *pd = (progress_data*)payload;

  pd->fetch_progress = *stats;

  clone_progress_stdout(pd);

  if (log)
  {
    log = false;
    SPAMLOG("libgit2", "clone_fetch_progress((git_indexer_progress *)%p, (void *)%p) = 0", stats, payload);
  }

  (void)log;

  return 0;
}

extern inline void clone_checkout_progress(const s8 *path, u64 current, u64 total, void *payload)
{
  static bool log = true;

  progress_data *pd = NULL;

  pd = (progress_data*)payload;

  pd->completed_steps = current;
  pd->total_steps = total;
  pd->path = path;

  clone_progress_stdout(pd);

  if (log && path != NULL)
  {
    log = false;
    SPAMLOG("libgit2", "clone_checkout_progress(\"%s\", %ld, %ld, (void *)%p) = (void)", path, current, total, payload);
  }

  (void)log;

  return;
}

#endif // CLONE_C_INCLUDED
