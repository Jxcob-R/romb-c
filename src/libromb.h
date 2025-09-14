/* API for raw data storage library, this is organised by tables, whic are
 * analogous to tables or relations */
#ifndef _ROMB_H
#define _ROMB_H

#include <linux/limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/cdefs.h>

__BEGIN_DECLS

/* Column spec types */
#define ROMB_I32_COL "I32"
#define ROMB_U32_COL "U32"
#define ROMB_INT_COL ROMB_I32_COL
#define ROMB_I64_COL "I64"
#define ROMB_U64_COL "U64"
#define ROMB_LONG_COL ROMB_I64_COL
#define ROMB_F32_COL "F32"
#define ROMB_F64_COL "F64"
#define ROMB_FLOAT_COL ROMB_F32_col
#define ROMB_DOUBLE_COL ROMB_F64_col
#define ROMB_CHAR_COL "CHR"
#define ROMB_STR_COL(n) "S" #n
#define ROMB_BOOL_COL "TOF"

#define ROMB_SUCCESS 0
#define ROMB_FAILURE 1

/* Type for column spec when creating a new table */
typedef char *romb_col_spec;

typedef bool (*selector_fn_t)(const void *);

/* Intialise the romb libary provided a directory for data storage
 * This is typically a hidden dot directory (i.e. some .app/) */
extern int
romb_init(const char data_dir[PATH_MAX]);

/* Intialise romb library given a single file model of data storage at the given
 * path */
extern int
romb_init_single_file(const char data_file[PATH_MAX]);

/* Create some new data table, given some path inside the previously given
 * directory
 * return -1 if creation is unsuccessful */
extern int
romb_create(romb_col_spec col_spec, const char *tbl_name);

/* return -1 if dropping table is unsuccessful */
extern int
romb_drop(const char *tbl_name);

/* Check if some given table already exists */
extern bool
romb_tbl_exists(const char *tbl_name);

/* Add entry to romb from data */
extern int
romb_add(const void *data, const char *tbl_name);

/* Select some rows from the given table given a selector function */
extern size_t
romb_select(void *data, size_t max, const char *tbl_name,
            selector_fn_t selector);

/* Count items in a table which match the given selector */
extern size_t
romb_count_matching(const char *tbl_name, selector_fn_t selector);

/* Delete data from table given deletor function matches
 * return number of deleted items */
extern size_t
romb_delete_if(const char *tbl_name, selector_fn_t deletor);


/* Delete data from table and read deleted items to memory location provided
 * return number of deleted items */
extern size_t
romb_delete_and_read(void *data, size_t max, const char *tbl_name);

__END_DECLS

#endif
