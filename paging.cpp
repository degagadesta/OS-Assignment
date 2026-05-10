#include "paging.h"
#include <stdexcept> // optional, we use simple throw

int paging(int logical_address, int page_size, const std::vector<int> &page_table)
{
    int page_number = logical_address / page_size;
    int offset = logical_address % page_size;
    if (page_number < 0 || page_number >= (int)page_table.size())
        throw "Page fault: page not in memory";
    int frame_number = page_table[page_number];
    return frame_number * page_size + offset;
}