#ifndef UNTAR_H_INCLUDED
#define UNTAR_H_INCLUDED

i32   untar_archive_copydata(struct archive *ar, struct archive *aw);
RCode untar_archive(i8 *filename, i8 *filter);
RCode untar_routine(i8 *filename);

#endif // UNTAR_H_INCLUDED
