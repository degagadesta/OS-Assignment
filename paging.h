#ifndef PAGING_H
#define PAGING_H

#include <vector>

// Translates a logical address to a physical address using a page table.
// page_table[i] = frame number for page i.
// Throws const char* on page fault.
int paging(int logical_address, int page_size, const std::vector<int> &page_table);

#endif