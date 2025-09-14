#include "init-path.h"
#include "libromb.h"

#include <sys/stat.h>

int
io_mkdir(const char data_dir[PATH_MAX]) {
    return mkdir(data_dir, _DIR_PERMS);
}

int
io_mkfile(const char data_dir[PATH_MAX]) {
    // TODO: Implement
    return 0;
}
