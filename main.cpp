#include <iostream>
#include <vector>
#include "paging.h"
#include "banker.h"

int main()
{
    using namespace std;

    // ---------- Paging Demonstration ----------
    cout << "=== Paging ===
            ";
        vector<int>
            page_table = {5, 8, 1, 3}; // page 0 -> frame 5, etc.
    int page_size = 1024;
    int logical_addr = 2050; // page 2 (2050/1024=2), offset 2
    try
    {
        int phys = paging(logical_addr, page_size, page_table);
        cout << "Logical address " << logical_addr
             << " -> Physical address " << phys << "

                                                   ";
    }
    catch (const char *msg)
    {
        cerr << msg << "

                       ";
    }

    // ---------- Banker's Algorithm Demonstration ----------
    cout << "=== Banker's Algorithm ===
            ";
        vector<int>
            available = {3, 3, 2};
    vector<vector<int>> max_need = {
        {7, 5, 3},
        {3, 2, 2},
        {9, 0, 2},
        {2, 2, 2},
        {4, 3, 3}};
    vector<vector<int>> allocation = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 2},
        {2, 1, 1},
        {0, 0, 2}};

    // Check initial safe state
    vector<int> safe_seq;
    bool safe = is_safe(available, max_need, allocation, safe_seq);
    cout << "Initial state safe? " << (safe ? "Yes" : "No") << "
                                                               ";
        if (safe)
    {
        cout << "Safe sequence: ";
        for (int i : safe_seq)
            cout << "P" << i << " ";
        cout << "
                ";
    }

    // Process 1 requests (1,0,2)
    vector<int> request = {1, 0, 2};
    bool granted = request_resources(available, max_need, allocation, 1, request);
    cout << "Request (1,0,2) from P1 granted? " << (granted ? "Yes" : "No") << "
                                                                               ";
        if (granted)
    {
        cout << "New available: ";
        for (int x : available)
            cout << x << " ";
        cout << "
                ";
    }
    return 0;
}