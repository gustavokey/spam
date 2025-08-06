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

u8 build_pkg(i8 *instructions, i8 *pkg)
{
  i8 *instructions_begin = NULL;
  i8 *cmd_begin          = NULL;
  i8 *cmd_end            = NULL;
  i8 *fpkg               = NULL;
  bool done              = false;

  instructions_begin = instructions;

  fpkg = build_find_pkg(instructions, pkg);

  if (fpkg == NULL)
    return RC_MISSING_PACKAGE_BUILD;

  build_should_mkdir(fpkg);

  while (!done)
  {
    cmd_begin = build_find_instructions(fpkg, &done);

    if (cmd_begin == NULL)
      return RC_MISSING_PACKAGE_BUILD;

    cmd_end = strrcreplace2(cmd_begin, '\n', '"', '\0');

    cmd_run_str(cmd_begin);

    *cmd_end = '"';

    fpkg = cmd_end;
  }

  return RC_SUCCESS;
}

i8 *build_find_instructions(i8 *instructions, bool *done)
{
  i8 *path = NULL;
  i8 *path_begin = NULL;

  path = strchr(instructions, '>') + 3;

  path_begin = path;

  *done = true;
  while (*path != '\n' && *done)
  {
    if (*path == '\\')
      *done = false;
    else
      ++path;
  }

  path = path_begin;

  return path;
}

void build_should_mkdir(i8 *instructions)
{
  i8 *directory = NULL; // @Note don't need to reset this pointer
  i8 *directory_end = NULL;

  directory = instructions;

  while (*directory != '>' && *directory != '\0')
  {
    switch (*directory) {
      case '+':
      {
        ++directory;
        directory_end = strcreplace(directory, '"', '\0');
        mkd(directory);
        *directory_end = '"';
      } break;
      case '@':
      {
        ++directory;
        directory_end = strcreplace(directory, '"', '\0');
        mkd(directory);
        changedir(directory);
        *directory_end = '"';
      } break; 
      case ':':
      {
        ++directory;
        directory_end = strcreplace(directory, '"', '\0');
        changedir(directory);
        *directory_end = '"';
      } break;
    }

    ++directory;
  }
}

i8 *build_find_pkg(i8 *instructions, i8 *pkg)
{
  i8 *ptr = NULL;
  i8 *pkg_begin = NULL;
  i8 *instructions_begin = NULL;
  i8 *pkg_address = NULL;

  pkg_begin = pkg;
  instructions_begin = instructions;

  while(*instructions != '\0')
  {
    if (*instructions == '^')
    {
      ptr = instructions;

      instructions += 1;

      while (*pkg == *instructions)
      {
        ++pkg;
        ++instructions;
      }

      if (*pkg == '\0' && *instructions == '"')
      {
        pkg = pkg_begin;
        instructions = instructions_begin;
        return ptr;
      }

      pkg = pkg_begin;
    }

    ++instructions;
  }

  return NULL;
}

u8 build_routine(string instructions, string repository, string homepath, i8 *filepath, i8 **pkgs)
{
  u8 rc = 0;
  u8 type = 0;
  i8 *fpkg = NULL;

  rc = pkgs_download(filepath, homepath, repository, *pkgs, &type);

  if (rc != RC_SUCCESS)
  {
    SPAMERROR("spam", "build_pkg((string *)%p, (i8 *)%p, (string *)%p, (i8 **)%p) = %d", &repository, filepath, &homepath, pkgs, rc);
    return rc;
  }

  if (filepath == NULL)
    return RC_REPOSITORY_NULL;

  if (type == URLTYPE_HTTPS)
  {
    changedir(homepath.ptr);
    archive_routine(filepath + homepath.length + 1);
    strnoext2(filepath + homepath.length + 1, 2);
    changedir(filepath);
  }
  else
    changedir(filepath);

  rc = build_pkg(instructions.ptr, *pkgs);

  if (rc != RC_SUCCESS)
  {
    SPAMERROR("spam", "build_pkg((i8 *)%p, \"%s\") = %d", instructions.ptr, *pkgs, rc);
    return rc;
  }

  if (*(pkgs + 1) == NULL)
    return RC_SUCCESS;

  ++pkgs;

  strrcreplace(filepath, '/', '\0'); // Remove .../packages/... => .../packages'\0'

  build_routine(instructions, repository, homepath, filepath, pkgs);

  SPAMLOG("spam", "build_pkg((string *)%p, (i8 *)%p, (string *)%p, (i8 **)%p) = %d", &repository, filepath, &homepath, pkgs, rc);

  return rc;
}

#endif // BUILD_C_INCLUDED
