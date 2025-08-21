#ifndef DOWNLOAD_C_INCLUDED
#define DOWNLOAD_C_INCLUDED

intern inline URLType download_get_url_type(s8 *url)
{
  s8 *pURL = NULL;

  if (url == NULL)
  {
    SPAMLOG("spam", "download_get_url_type((s8 *)NULL) = %d", URLTYPE_UNKNOWN);
    return URLTYPE_UNKNOWN;
  }

  pURL = url;

  while (*pURL != '\0')
    ++pURL;

  if (*(pURL - 4) == '.' &&
      *(pURL - 3) == 'g' &&
      *(pURL - 2) == 'i' &&
      *(pURL - 1) == 't')
  {
    return URLTYPE_GIT;
  }

  SPAMLOG("spam", "download_get_url_type(%p) = %d", url, URLTYPE_ARCHIVE);

  return URLTYPE_ARCHIVE;
}

intern inline s8 *download_get_url_ptr(s8 *instructions, s8 *pkg)
{
  s8 *found = NULL;

  if (pkg == NULL)
  {
    SPAMLOG("spam", "download_get_url_ptr(%p, (s8 *)NULL) = \"?unknown?\"", instructions);
    return "?unknown?";
  }

  found = find_package(instructions, pkg);

  if (!found)
  {
    SPAMLOG("spam", "download_get_url_ptr(%p, \"%s\") = NULL", instructions, pkg);
    return NULL;
  }

  found = strchr(found, ' ') + 1;

  SPAMLOG("spam", "download_get_url_ptr(%p, \"%s\") = (s8 *)%p", instructions, pkg, found);

  return found;
}

intern inline bool download_url_find(s8 *instructions, s8 *pkg)
{
  s8 *pkg_begin = NULL;
  s8 *url       = NULL;

  if (pkg == NULL)
  {
    SPAMLOG("spam", "download_url_find(%p, (s8 *)NULL) = false", instructions);
    return false;
  }

  pkg_begin = pkg;
  url = instructions;

  while (*url != '\0')
  {
    if (*url == '^')
    {
      ++url;

      while (*url == *pkg)
      {
        ++pkg;
        ++url;
      }

      if (*pkg == '\0' && *url == ' ')
      {
        pkg = pkg_begin;
        SPAMLOG("spam", "download_url_find(%p, \"%s\") = true", instructions, pkg_begin);
        return true;
      }

      pkg = pkg_begin;
    }

    ++url;
  }

  SPAMLOG("spam", "download_url_find(%p, \"%s\") = false", instructions, pkg);

  return false;
}

inline RCode download_package(btrC_String instructions, btrC_String homepath, s8 *filepath, s8 *pkg, u8 *type)
{
  RCode rc    = 0;
  s8 *pkgname = NULL;
  s8 *pURL    = NULL;
  s8 *pURLend = NULL;

  if (homepath.length >= FILEPATH_BUFFER + NAME_BUFFER - 4)
    return RC_BUFFER_OVERFLOW;

  pURL = download_get_url_ptr(instructions.ptr, pkg);

  if (!pURL)
  {
    SPAMLOG("spam", "download_package((btrC_String)%p, (btrC_String)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &instructions, &homepath, filepath, pkg, *type);
    return RC_URL_UNKNOWN;
  }

  pURLend = strreplace(pURL, '"', '\0');

  if (pURLend == NULL)
  {
    SPAMLOG("spam", "download_package((btrC_String)%p, (btrC_String)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &instructions, &homepath, filepath, pkg, *type);
    return RC_URL_UNKNOWN;
  }

  *type = download_get_url_type(pURL);

  pkgname = strrchr(pkg, '/') + 1;

  // @Note appending... '$HOME/.local/share/spam/packages' -> '$HOME/.local/share/spam/packages/pkgname'
  memcpy(filepath, homepath.ptr, sizeof(s8) * (homepath.length + 1));
  *(filepath + homepath.length) = '/'; // @Note make sure to end with '/'
  *(filepath + homepath.length + 1) = '\0';
  memcpy(filepath + homepath.length + 1, pkgname, sizeof(s8) * (strlen(pkgname) + 1));

  switch(*type)
  {
    case URLTYPE_UNKNOWN:
    {
      SPAMLOG("spam", "download_package((btrC_String)%p, (btrC_String)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &instructions, &homepath, filepath, pkg, *type);
      return false;
    } break;
    case URLTYPE_GIT:
    {
      rc = clone_git_repository(pURL, filepath);
    } break;
    case URLTYPE_ARCHIVE:
    {
      //(pURLend - 6); // '.tar.*z\0'
                       //          ^ << x7
      memcpy(filepath + strlen(filepath), (pURLend - 7), sizeof(s8) * 8);
      rc = https_download(pURL, filepath);

      if (rc < 0)
        rc = RC_HTTPS_ERROR;
      else
        rc = RC_SUCCESS;
    } break;
    default:
    {
      SPAMLOG("spam", "download_package((btrC_String)%p, (btrC_String)%p, (i8*)%p, \"%s\", %d) = RC_URL_UNKNOWN", &instructions, &homepath, filepath, pkg, *type);
      return RC_UNKNOWN_ERROR;
    } break;
  }

  *pURLend = '"';

  SPAMLOG("spam", "download_package((btrC_String)%p, (btrC_String)%p, (i8*)%p, \"%s\", %d) = %s", &instructions, &homepath, filepath, pkg, *type, rcodes[rc]);

  return rc;
}

#endif // DOWNLOAD_C_INCLUDED
