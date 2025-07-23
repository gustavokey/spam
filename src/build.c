#ifndef BUILD_C_INCLUDED
#define BUILD_C_INCLUDED

string build_instructions_load(i8 *path)
{
  string builds = {0};

  builds = file_string(path);

  if (builds.ptr == NULL)
  {
    SPAMLOG("spam", "build_builds_load((i8 *)%p) = (string){0}", path);
    builds = (string){ .ptr = "null", .length = 5 };
    return builds;
  }

  SPAMLOG("spam", "build_builds_load((i8 *)%p) = (string)%p", path, &builds);

  return builds;
}

void build_instructions_unload(string builds)
{
  free_string(builds);

  SPAMLOG("spam", "build_instructions_unload((string)) = (void)");

  return;
}

u8 build_pkgs(string repository, string homepath, i8 *filepath, i8 **pkgs)
{
  u8 rc = 0;

  rc = pkgs_download(filepath, homepath, repository, *pkgs);

  if (rc != RC_SUCCESS)
  {
    SPAMERROR("spam", "build_pkg((string *)%p, (i8 *)%p, (string *)%p, (i8 **)%p) = %d", &repository, filepath, &homepath, pkgs, rc);
    return rc;
  }

  if (filepath == NULL)
    return RC_REPOSITORY_NULL;

  SPAMTODO("spam", "Build package!");

  if (*(pkgs + 1) == NULL)
    return RC_SUCCESS;

  strrcreplace(filepath, '/', '\0');

  ++pkgs;

  build_pkgs(repository, homepath, filepath, pkgs);

  return rc;
}

#endif // BUILD_C_INCLUDED
