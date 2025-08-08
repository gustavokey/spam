#ifndef UNTAR_C_INCLUDED
#define UNTAR_C_INCLUDED

i32 untar_archive_copydata(struct archive *ar, struct archive *aw)
{
  const void *buff = NULL;
  i64 offset = 0;
  u64 size = 0;
  i32 r = 0;

  for (;;)
  {
    r = archive_read_data_block(ar, &buff, &size, &offset);

    if (r == ARCHIVE_EOF)
     return (ARCHIVE_OK);

    if (r != ARCHIVE_OK)
      return (r);

    r = archive_write_data_block(aw, buff, size, offset);

    if (r != ARCHIVE_OK)
    {
      SPAMERROR("libarchive", "archive_write_data_block() = \"%s\"", archive_error_string(aw));
      return (r);
    }
  }

  return 0;
}

RCode untar_archive(i8 *filename, i8 *filter)
{
  struct archive *a = NULL;
  struct archive *ext = NULL;
  struct archive_entry *entry = NULL;
  i32 r = 0;

  if (filter == NULL)
    return RC_NULL;

  a = archive_read_new();
  ext = archive_write_disk_new();
  archive_write_disk_set_options(ext, ARCHIVE_EXTRACT_TIME);
  archive_read_support_format_tar(a);

  switch (*filter) {
    case 'g':
    {
      archive_read_support_filter_gzip(a);
    } break;
    case 'x':
    {
      archive_read_support_filter_xz(a);
    } break; }

  r = archive_read_open_filename(a, filename, 10240);

  for (;;) 
  {
    r = archive_read_next_header(a, &entry);

    if (r == ARCHIVE_EOF)
      break;

    if (r != ARCHIVE_OK)
    {
      SPAMERROR("libarchive", "archive_read_next_header((archive *)%p) = \"%s\"", a, archive_error_string(a));
      return RC_UNTAR_ERROR;
    }

    r = archive_write_header(ext, entry);

    if (r != ARCHIVE_OK)
    {
      SPAMERROR("libarchive", "archive_write_header((archive *)%p) = \"%s\"", ext, archive_error_string(ext));
      return RC_UNTAR_ERROR;
    }

    else
    {
      untar_archive_copydata(a, ext);
      r = archive_write_finish_entry(ext);

      if (r != ARCHIVE_OK)
      {
        SPAMERROR("libarchive", "archive_write_finish_entry((archive *)%p) = \"%s\"", ext, archive_error_string(ext));

        return RC_UNTAR_ERROR;
      }
    }
  }

  archive_read_close(a);
  archive_read_free(a);

  archive_write_close(ext);
  archive_write_free(ext);

  SPAMLOG("libarchive", "archive_untar(\"%s\") = 0", filename);

  return RC_SUCCESS;
}

RCode untar_routine(i8 *filename)
{
  u8 rc = 0;
  i8 *ext = NULL;

  ext = strrchr(filename, '.') - 4;

  if (strcmp(ext, ".tar.xz") == 0)
    rc = untar_archive(filename, "xz");
  else if (strcmp(ext, ".tar.gz") == 0)
    rc = untar_archive(filename, "gz");

  return rc;
}

#endif // UNTAR_C_INCLUDED
