#include "libromb.h"

#include <linux/limits.h>
#include <string.h>

#undef _ROMB_DELIM_C
#define _ROMB_DELIM_C '\0'

static char _DATA_DIR[PATH_MAX];
static char _DATA_FILE[PATH_MAX];

/* Copy string of fixed known size safely (i.e. checking for null byte first) */
static inline void
safe_strncpy(char *dest, const char *src, size_t max_len) {
    size_t len = strnlen(src, max_len);
    (void)strncpy(dest, src, len);
    dest[len] = 0;
}

int
romb_init(const char data_dir[PATH_MAX]) {
    // Set _DATA_DIR
    safe_strncpy(_DATA_DIR, data_dir, PATH_MAX);

    return ROMB_SUCCESS;
}

int
romb_init_single_file(const char data_file[PATH_MAX]) {
    // Set _DATA_FILE
    safe_strncpy(_DATA_FILE, data_file, PATH_MAX);

    return ROMB_SUCCESS;
}

int
romb_create(romb_col_spec col_spec, const char *tbl_name) {
    return ROMB_SUCCESS;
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
