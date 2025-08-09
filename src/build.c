#ifndef BUILD_C_INCLUDED
#define BUILD_C_INCLUDED

string build_instructions_load(void)
{
  string instructions = {0};
  i8 *home = NULL;

  home = getenv("HOME");

  instructions = file_string( fmt("%s/"INSTRUCTIONS_PATH, home) );

  if (instructions.ptr == NULL)
  {
    SPAMLOG("spam", "build_instructions_load(void) = (string){0}");
    return (string){ .ptr = NULL, .length = 0 };
  }

  SPAMLOG("spam", "build_instructions_load(void) = (string)%p", &instructions);

  return instructions;
}

void build_instructions_unload(string builds)
{
  string_free(builds);

  SPAMLOG("spam", "build_instructions_unload((string)) = (void)");

  return;
}

RCode build_pkg(i8 *instructions, i8 *pkg)
{
  i8 *cmd_begin          = NULL;
  i8 *cmd_end            = NULL;
  i8 *fpkg               = NULL;
  bool done              = false;

  if (instructions == NULL)
    return RC_INSTRUCTIONS_NULL;

  fpkg = build_find_pkg(instructions, pkg);

  if (fpkg == NULL)
    return RC_MISSING_PACKAGE_BUILD;

  build_should_mkdir(fpkg);

  build_should_setenv(fpkg);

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
  i8 *directory = NULL; // @Note no need to reset this pointer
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

  return;
}

void build_should_setenv(i8 *instructions)
{
  i8 *env = NULL;
  i8 *flag = NULL;
  i8 *env_end = NULL;

  env = instructions;

  while (*env != '>' && *env != '\0')
  {
    if ( *(env - 2) == ' ' &&
         *(env - 1) == '"' &&
         *(env - 0) == '.' )
    {
      ++env;
      env_end = strrcreplace2(env, '\n', '"', '\0');
      flag = strcreplace(env, '=', '\0');

      catenv(env, flag + 1);

      *env_end = '"';
      *flag = '=';

      env += (env_end - env);
    }

    ++env;
  }

  return;
}

i8 *build_find_pkg(i8 *instructions, i8 *pkg)
{
  i8 *ptr = NULL;
  i8 *pkg_begin = NULL;
  i8 *instructions_begin = NULL;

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

RCode build_routine(string instructions, string repository, string homepath, i8 *filepath, i8 **pkgs)
{
  u8 rc = 0;
  u8 type = 0;

  if (strcmp(*pkgs, rcodes[RC_PACKAGE_UNKNOWN]) != 0)
  {
    rc = pkgs_download(repository, homepath, filepath, *pkgs, &type);

    if (rc != RC_SUCCESS)
    {
      SPAMERROR("spam", "build_routine((string *)%p, (i8 *)%p, (string *)%p, (i8 **)%p) = %d", &repository, filepath, &homepath, pkgs, rc);
      return rc;
    }

    if (filepath == NULL)
      return RC_REPOSITORY_NULL;

    if (type == URLTYPE_ARCHIVE)
    {
      changedir(homepath.ptr);
      SPAMLOG("spam", "Unpacking '%s'...", filepath);
      untar_routine(filepath + homepath.length + 1);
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
  }

  if (*(pkgs + 1) == NULL)
  {
    SPAMLOG("spam", "build_routine((string *)%p, (i8 *)%p, (string *)%p, (i8 **)%p) = %d", &repository, filepath, &homepath, pkgs, rc);
    return rc;
  }

  ++pkgs;

  strrcreplace(filepath, '/', '\0'); // Remove .../packages/... => .../packages'\0'

  build_routine(instructions, repository, homepath, filepath, pkgs);

  SPAMLOG("spam", "build_routine((string *)%p, (i8 *)%p, (string *)%p, (i8 **)%p) = %d", &repository, filepath, &homepath, pkgs, rc);

  return rc;
}

#endif // BUILD_C_INCLUDED
