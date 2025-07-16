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

u8 build_pkg(i8 *filepath, i8 *pkg)
{
  if (filepath == NULL)
    return RC_REPOSITORY_NULL;

  changedir(filepath);

  return RC_SUCCESS;
}

#endif // BUILD_C_INCLUDED
