#ifndef BUILD_C_INCLUDED
#define BUILD_C_INCLUDED

extern inline btrC_String build_instructions_load(void)
{
  btrC_String instructions = {0};
  s8 *home = NULL;

  home = getenv("HOME");

  instructions = file_string( fmt("%s/"INSTRUCTIONS_PATH, home) );

  if (instructions.ptr == NULL)
  {
    SPAMLOG("spam", "build_instructions_load(void) = (btrC_String){0}");
    return (btrC_String) {0};
  }

  SPAMLOG("spam", "build_instructions_load(void) = (btrC_String)%p", &instructions);

  return instructions;
}

intern inline void build_instructions_unload(btrC_String builds)
{
  string_free(builds);

  SPAMLOG("spam", "build_instructions_unload((btrC_String)) = (void)");

  return;
}

intern inline RCode build_package(s8 *instructions, s8 *pkg)
{
  s8 *cmd_begin          = NULL;
  s8 *cmd_end            = NULL;
  s8 *fpkg               = NULL;
  bool done              = false;
  s32 rc                 = 0;

  if (instructions == NULL)
    return RC_INSTRUCTIONS_NULL;

  fpkg = find_package(instructions, pkg);

  if (fpkg == NULL)
    return RC_MISSING_PACKAGE_BUILD;

  build_should_mkdir(fpkg);

  build_should_setenv(fpkg);

  while (!done)
  {
    cmd_begin = build_find_commands(fpkg, &done);

    if (cmd_begin == NULL)
      return RC_MISSING_PACKAGE_BUILD;

    cmd_end = strreplace(cmd_begin, '"', '\0', .reverse = '\n');

    rc = cmd_run_str(cmd_begin);
    if (rc)
      return RC_BUILD_CMD_FAILED;

    *cmd_end = '"';

    fpkg = cmd_end;
  }

  return RC_SUCCESS;
}

intern inline s8 *build_find_commands(s8 *instructions, bool *done)
{
  s8 *path = NULL;
  s8 *path_begin = NULL;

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

intern inline void build_should_mkdir(s8 *instructions)
{
  s8 *directory = NULL; // @Note no need to reset this pointer
  s8 *directory_end = NULL;
  bool quit = false; 

  directory = instructions;

  while (!quit)
  {
    quit = ( (bool)(*(directory + 0) == '>'  && *(directory + 1) == '>') | (bool)(*(directory + 0) == '\n' && *(directory + 1) == '\n') );

    if ( *(directory - 1) == '"' && 
         *(directory - 0) == '+' )
    {
      ++directory;
      directory_end = strreplace(directory, '"', '\0');
      mkd(directory);
      *directory_end = '"';
    }
    if ( *(directory - 1) == '"' && 
         *(directory - 0) == '@' )
    {
      ++directory;
      directory_end = strreplace(directory, '"', '\0');
      mkd(directory);
      changedir(directory);
      *directory_end = '"';
    }
    if ( *(directory - 1) == '"' && 
         *(directory - 0) == '~' )
    {
      ++directory;
      directory_end = strreplace(directory, '"', '\0');
      changedir(directory);
      *directory_end = '"';
    }

    ++directory;
  }

  return;
}

intern inline void build_should_setenv(s8 *instructions)
{
  s8 *env = NULL;
  s8 *flag = NULL;
  s8 *env_end = NULL;

  env = instructions;

  while (*env != '>' && *env != '\0')
  {
    if ( *(env - 2) == ' ' &&
         *(env - 1) == '"' &&
         *(env - 0) == '.' )
    {
      ++env;
      env_end = strreplace(env, '"', '\0', .reverse = '\n');
      flag = strreplace(env, '=', '\0');

      catenv(env, flag + 1);

      *env_end = '"';
      *flag = '=';

      env += (env_end - env);
    }

    ++env;
  }

  return;
}

extern inline RCode build_routine(btrC_String instructions, btrC_String homepath, s8 *filepath, s8 **pkgs)
{
  u8 rc = 0;
  u8 type = 0;

  if (strcmp(*pkgs, rcodes[RC_PACKAGE_UNKNOWN]) != 0)
  {
    rc = download_package(instructions, homepath, filepath, *pkgs, &type);

    if (rc != RC_SUCCESS)
      return rc;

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

    rc = build_package(instructions.ptr, *pkgs);

    if (rc != RC_SUCCESS)
    {
      SPAMERROR("spam", "build_package((s8 *)%p, \"%s\") = %d", instructions.ptr, *pkgs, rc);
      return rc;
    }
  }

  if (*(pkgs + 1) == NULL)
  {
    SPAMLOG("spam", "build_routine((btrC_String *)%p, (s8 *)%p, (btrC_String *)%p, (s8 **)%p) = %d", &instructions, filepath, &homepath, pkgs, rc);
    return rc;
  }

  ++pkgs;

  strreplace(filepath, '/', '\0', .reverse = 1); // Remove .../packages/... => .../packages'\0'

  build_routine(instructions, homepath, filepath, pkgs);

  SPAMLOG("spam", "build_routine((btrC_String *)%p, (s8 *)%p, (btrC_String *)%p, (s8 **)%p) = %d", &instructions, filepath, &homepath, pkgs, rc);

  return rc;
}

#endif // BUILD_C_INCLUDED
