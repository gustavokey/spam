#ifndef CLONE_H_INCLUDED
#define CLONE_H_INCLUDED

#include "git2.h"

typedef struct progress_data {
  git_indexer_progress fetch_progress;
  u64 completed_steps;
  u64 total_steps;
  const s8 *path;
} progress_data;

intern inline void clone_progress_stdout(const progress_data *pd);
intern inline s32  clone_fetch_progress(const git_indexer_progress *stats, void *payload);
extern inline void clone_checkout_progress(const s8 *path, u64 current, u64 total, void *payload);

#endif // CLONE_H_INCLUDED
