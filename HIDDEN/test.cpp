#include "../src/elog.h"

int main(void)
{
    int pass_block_id = 1;
    int row = pass_block_id / 16;
    int column = pass_block_id % 16;
    elog_d(row);
    elog_d(column);
    return 0;
}