/* Internal functions for intialising data paths */
#ifndef _IO_INIT_PATH_H
#define _IO_INIT_PATH_H

#include <linux/limits.h>

/* Directory permissions */
#define _DIR_PERMS 0755
/* Default file permissions */
#define _FILE_PERMS 0666

/* Make directory for data entry at path provided
 * permissions default to _DIR_PERMS */
extern int
io_mkdir(const char dir_path[PATH_MAX]);

/* Make file for data entry at path provided
 * permissions default to _FILE_PERMS */
extern int
io_mkfile(const char file_path[PATH_MAX]);

#endif
