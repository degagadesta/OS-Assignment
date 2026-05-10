#ifndef BANKER_H
#define BANKER_H

#include <vector>

// Check if the system is in a safe state.
// Returns true and fills safe_sequence with process indices if safe.
bool is_safe(const std::vector<int> &available,
             const std::vector<std::vector<int>> &max_need,
             const std::vector<std::vector<int>> &allocation,
             std::vector<int> &safe_sequence);

// Process 'process' requests 'request' resources.
// Modifies available and allocation if request is granted.
// Returns true if granted, false otherwise (postponed or denied).
bool request_resources(std::vector<int> &available,
                       const std::vector<std::vector<int>> &max_need,
                       std::vector<std::vector<int>> &allocation,
                       int process,
                       const std::vector<int> &request);

#endif