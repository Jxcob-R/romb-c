/* Internal functions for handling new data tables */
#ifndef _TBL_ADD_H
#define _TBL_ADD_H

#include "libromb.h"

extern int
tbl_add_table(romb_col_spec col_spec, const char *tbl_name,
              const char *data_dir);

#endif
