#ifndef CLONE_H_INCLUDED
#define CLONE_H_INCLUDED

#include "git2.h"

typedef struct progress_data {
  git_indexer_progress fetch_progress;
  u64 completed_steps;
  u64 total_steps;
  const i8 *path;
} progress_data;

void clone_progress_stdout(const progress_data *pd);
i32  clone_fetch_progress(const git_indexer_progress *stats, void *payload);
void clone_checkout_progress(const i8 *path, u64 current, u64 total, void *payload);

#endif // CLONE_H_INCLUDED
