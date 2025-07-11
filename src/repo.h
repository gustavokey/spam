#ifndef REPO_H_INCLUDED
#define REPO_H_INCLUDED

#define REPO_PATH "./repository"

void repo_pkgs_update(void);
void repo_pkgs_list(void);
void repo_pkgs_sync(void);
i8  *repo_pkgs_url(i8 *repo, i8 *name); // Returns the pointer to the matching package url

#endif // REPO_H_INCLUDED
