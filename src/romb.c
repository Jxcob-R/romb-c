#include "io/init-path.h"
#include "libromb.h"
#include "tbl/add.h"

#include <asm-generic/errno-base.h>
#include <errno.h>
#include <linux/limits.h>
#include <stdio.h>
#include <string.h>

#undef _ROMB_DELIM_C
#define _ROMB_DELIM_C '\0'

#define err_info(...) fprintf(stderr, "libromb: " __VA_ARGS__);

/* Directories for data storage, only *one* should be used at once */

static char _data_dir[PATH_MAX];  /* Data directory for current application */
static char _data_file[PATH_MAX]; /* Data file for current application */

static bool _use_file = false;

/* Copy string of fixed known size safely (i.e. checking for null byte first) */
static inline void
safe_strncpy(char *dest, const char *src, size_t max_len) {
    size_t len = strnlen(src, max_len);
    (void)strncpy(dest, src, len);
    dest[len] = 0;
}

int
romb_init(const char data_dir[PATH_MAX]) {
    // Set _data_dir
    if (_use_file) {
#ifndef NDEBUG
        err_info("Cannot use data directory when single file is being used");
#endif
        return ROMB_FAILURE;
    }

    safe_strncpy(_data_dir, data_dir, PATH_MAX);

    if (io_mkdir(data_dir) == 0) {
        // This should be redundant
        _use_file = false;
        return ROMB_SUCCESS;
    }
    // TODO: Consider best placement of this code
#ifndef NDEBUG
    if (errno == EACCES || errno == ENOTDIR || errno == EINVAL) {
        err_info("Path not accessible or invalid\n");
    } else if (errno == EEXIST) {
        err_info("Directory already exists");
    }
#endif
    return ROMB_FAILURE;
}

int
romb_init_single_file(const char data_file[PATH_MAX]) {
    // Set _data_file
    if (_use_file) {
        safe_strncpy(_data_file, data_file, PATH_MAX);
    }

    if (io_mkfile(data_file) == 0) {
        _use_file = true;
        return ROMB_SUCCESS;
    }

    return ROMB_FAILURE;
}

int
romb_create(romb_col_spec col_spec, const char *tbl_name) {
    if (!col_spec) {
        return ROMB_FAILURE;
    }
    if (_use_file) {
        return ROMB_FAILURE;
    }

    if (tbl_add_table(col_spec, tbl_name, _data_dir) == 0) {
        return ROMB_SUCCESS;
    }
    return ROMB_FAILURE;
}

int
romb_drop(const char *tbl_name) {
    return ROMB_SUCCESS;
}

bool
romb_tbl_exists(const char *tbl_name) {
    return ROMB_SUCCESS;
}

int
romb_add(const void *data, const char *tbl_name) {
    return ROMB_SUCCESS;
}

size_t
romb_select(void *data, size_t max, const char *tbl_name,
            selector_fn_t selector) {}

size_t
romb_count_matching(const char *tbl_name, selector_fn_t selector) {
    return 0;
}

size_t
romb_delete_if(const char *tbl_name, selector_fn_t deletor) {
    return 0;
}

size_t
romb_delete_and_read(void *data, size_t max, const char *tbl_name) {
    return 0;
}
