#ifndef UNTAR_H_INCLUDED
#define UNTAR_H_INCLUDED

s32   untar_archive_copydata(struct archive *ar, struct archive *aw);
RCode untar_archive(s8 *filename, s8 *filter);
RCode untar_routine(s8 *filename);

#endif // UNTAR_H_INCLUDED
