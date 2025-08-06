#ifndef UNTAR_H_INCLUDED
#define UNTAR_H_INCLUDED

i32   copy_data(struct archive *ar, struct archive *aw);
RCode archive_untar(i8 *filename, i8 *filter);
RCode archive_routine(i8 *filename);

#endif // UNTAR_H_INCLUDED
