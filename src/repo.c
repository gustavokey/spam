
#ifndef REPO_C_INCLUDED
#define REPO_C_INCLUDED

void repo_pkgs_update(void)
{
  SPAMLOG("spam", "repo_pkgs_update(void)");

  file_write(REPO_PATH"/packages.repo", MAIN_REPOSITORY());

  return;
}

void repo_pkgs_list(void)
{
  SPAMLOG("spam", "repo_pkgs_list(void)");

  file_print(REPO_PATH"/packages.repo");

  return;
}

void repo_pkgs_sync(void)
{
  SPAMLOG("spam", "repo_pkgs_sync(void)");

  repo_pkgs_update();
  repo_pkgs_list();

  return;
}

i8 *repo_pkgs_url(i8 *repo, i8 *name)
{
  bool equal = false;
  i8 *name_begin = NULL;
  i8 *repo_begin = NULL;

  name_begin = name;
  repo_begin = repo;

  if (name == NULL)
  {
    SPAMERROR("spam", "repo_pkgs_url(%p, (i8 *)NULL)", repo);
    return NULL;
  }

  for (u64 i = 0; *repo != '\0'; ++i)
  {
    if (*repo == '^')
    {
      ++repo;

      for (u32 n = 0; *repo != ' '; ++n)
      {
        equal = *repo == *name ? true : false;

        ++name;
        ++repo;
      }

      name = name_begin;

      if (equal)
      {
        ++repo;
        SPAMLOG("spam", "repo_pkgs_url(%p, \"%s\") = %p", repo_begin, name_begin, repo);
        return repo;
      }
    }

    ++repo;
  }

  SPAMERROR("spam", "repo_pkgs_url(%p, \"%s\") = \"Unknown\"", repo_begin, name_begin);

  return "Unknown";
}

#endif // REPO_C_INCLUDED
