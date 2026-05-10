#include "banker.h"

bool is_safe(const std::vector<int> &available,
             const std::vector<std::vector<int>> &max_need,
             const std::vector<std::vector<int>> &allocation,
             std::vector<int> &safe_sequence)
{
    int p = allocation.size(); // number of processes
    int r = available.size();  // number of resource types
    std::vector<int> work = available;
    std::vector<bool> finish(p, false);
    safe_sequence.clear();

    while ((int)safe_sequence.size() < p)
    {
        bool found = false;
        for (int i = 0; i < p; ++i)
        {
            if (!finish[i])
            {
                bool can = true;
                // Check if need[i] <= work
                for (int j = 0; j < r; ++j)
                {
                    if (max_need[i][j] - allocation[i][j] > work[j])
                    {
                        can = false;
                        break;
                    }
                }
                if (can)
                {
                    // Add allocated resources back to work
                    for (int j = 0; j < r; ++j)
                        work[j] += allocation[i][j];
                    finish[i] = true;
                    safe_sequence.push_back(i);
                    found = true;
                }
            }
        }
        if (!found)
            return false; // no process can proceed -> unsafe
    }
    return true;
}

bool request_resources(std::vector<int> &available,
                       const std::vector<std::vector<int>> &max_need,
                       std::vector<std::vector<int>> &allocation,
                       int process,
                       const std::vector<int> &request)
{
    int r = available.size();

    // 1. Check if request <= need
    for (int j = 0; j < r; ++j)
        if (request[j] > max_need[process][j] - allocation[process][j])
            return false;

    // 2. Check if request <= available
    for (int j = 0; j < r; ++j)
        if (request[j] > available[j])
            return false;

    // 3. Tentatively allocate
    for (int j = 0; j < r; ++j)
    {
        available[j] -= request[j];
        allocation[process][j] += request[j];
    }

    // 4. Check safety
    std::vector<int> safe_seq;
    if (is_safe(available, max_need, allocation, safe_seq))
        return true;

    // 5. Unsafe – rollback
    for (int j = 0; j < r; ++j)
    {
        available[j] += request[j];
        allocation[process][j] -= request[j];
    }
    return false;
}