#define BETTER_C_ALL
#include "../resources/betterC.h"

#include "archive.h"
#include <sys/acl.h>

i32 archive_untar(i8 *filename);
i32 copy_data(struct archive *ar, struct archive *aw);

i32 main(void)
{
  i8 *arcfile = "hello.tar.gz";
  i32 rc = 0;

  rc = archive_untar(arcfile);

  if (rc != 0)
  {
    BETTER_CLOG("untar", "archive_untar(\"%s\") = %d", arcfile, rc);
    BETTER_CERROR("untar", "RC: Failed");
    return rc;
  }

  BETTER_CLOG("untar", "Running: '%s' => 'hello.txt'", arcfile);
  file_print("hello.txt");
  BETTER_CLOG("untar", "RC: Successful");

  return 0;
}

i32 archive_untar(i8 *filename)
{
  struct archive *a = NULL;
  struct archive *ext = NULL;
  struct archive_entry *entry = NULL;
  i32 rc = 0;

  a = archive_read_new();
  ext = archive_write_disk_new();
  archive_write_disk_set_options(ext, ARCHIVE_EXTRACT_TIME);
  archive_read_support_format_tar(a);
  archive_read_support_filter_gzip(a);

  rc = archive_read_open_filename(a, filename, 10240);

  for (;;) 
  {
    rc = archive_read_next_header(a, &entry);

    if (rc == ARCHIVE_EOF)
      break;

    if (rc != ARCHIVE_OK)
    {
      BETTER_CERROR("libarchive", "archive_read_next_header() = %s\n", archive_error_string(a));
      return rc;
    }

    rc = archive_write_header(ext, entry);

    if (rc != ARCHIVE_OK)
    {
      BETTER_CERROR("libarchive", "archive_write_header() = %s\n", archive_error_string(ext));
      return rc;
    }

    else
    {
      copy_data(a, ext);
      rc = archive_write_finish_entry(ext);

      if (rc != ARCHIVE_OK)
      {
        BETTER_CERROR("libarchive", "archive_write_finish_entry() = %s\n", archive_error_string(ext));

        return rc;
      }
    }
  }

  archive_read_close(a);
  archive_read_free(a);

  archive_write_close(ext);
  archive_write_free(ext);

  return 0;
}


i32 copy_data(struct archive *ar, struct archive *aw)
{
	i32 r;
	const void *buff;
	u64 size;
#if ARCHIVE_VERSION_NUMBER >= 3000000
	i64 offset;
#else
	off_t offset;
#endif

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
    		printf("archive_write_data_block() = %s\n", archive_error_string(aw));
    		return (r);
  		}
 	}
}
o