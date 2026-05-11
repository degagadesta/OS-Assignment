#include <iostream>
#include <vector>
#include "paging.h"
#include "banker.h"

using namespace std;

int main()
{
    int choice;

    do
    {
        cout << "\n=================================\n";
        cout << " Operating System Algorithms Menu\n";
        cout << "=================================\n";
        cout << "1. Paging Technique\n";
        cout << "2. Banker's Algorithm\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice)
        {
            // ---------- PAGING ----------
            case 1:
            {
                cout << "\n=== Paging Technique ===\n";

                int n;

                cout << "Enter number of pages: ";
                cin >> n;

                vector<int> page_table(n);

                cout << "Enter frame numbers:\n";

                for(int i = 0; i < n; i++)
                {
                    cin >> page_table[i];
                }

                int page_size;

                cout << "Enter page size: ";
                cin >> page_size;

                int logical_addr;

                cout << "Enter logical address: ";
                cin >> logical_addr;

                try
                {
                    int phys = paging(
                        logical_addr,
                        page_size,
                        page_table
                    );

                    cout << "\nLogical address "
                         << logical_addr
                         << " -> Physical address "
                         << phys << "\n";
                }
                catch(const char* msg)
                {
                    cerr << msg << "\n";
                }

                break;
            }

            // ---------- BANKER'S ALGORITHM ----------
            case 2:
            {
                cout << "\n=== Banker's Algorithm ===\n";

                int p, r;

                // Number of processes and resources
                cout << "Enter number of processes: ";
                cin >> p;

                cout << "Enter number of resource types: ";
                cin >> r;

                // Available resources
                vector<int> available(r);

                cout << "Enter available resources:\n";

                for(int i = 0; i < r; i++)
                {
                    cin >> available[i];
                }

                // Maximum Need Matrix
                vector<vector<int>> max_need(
                    p,
                    vector<int>(r)
                );

                cout << "Enter Maximum Need Matrix:\n";

                for(int i = 0; i < p; i++)
                {
                    for(int j = 0; j < r; j++)
                    {
                        cin >> max_need[i][j];
                    }
                }

                // Allocation Matrix
                vector<vector<int>> allocation(
                    p,
                    vector<int>(r)
                );

                cout << "Enter Allocation Matrix:\n";

                for(int i = 0; i < p; i++)
                {
                    for(int j = 0; j < r; j++)
                    {
                        cin >> allocation[i][j];
                    }
                }

                // Check Safe State
                vector<int> safe_seq;

                bool safe = is_safe(
                    available,
                    max_need,
                    allocation,
                    safe_seq
                );

                cout << "\nInitial state safe? "
                     << (safe ? "Yes" : "No")
                     << "\n";

                if(safe)
                {
                    cout << "Safe sequence: ";

                    for(int i : safe_seq)
                    {
                        cout << "P" << i << " ";
                    }

                    cout << "\n";
                }

                // Request Resources
                int process_id;

                cout << "\nEnter process number making request: ";
                cin >> process_id;

                vector<int> request(r);

                cout << "Enter request vector:\n";

                for(int i = 0; i < r; i++)
                {
                    cin >> request[i];
                }

                bool granted = request_resources(
                    available,
                    max_need,
                    allocation,
                    process_id,
                    request
                );

                cout << "\nRequest granted? "
                     << (granted ? "Yes" : "No")
                     << "\n";

                if(granted)
                {
                    cout << "New available resources: ";

                    for(int x : available)
                    {
                        cout << x << " ";
                    }

                    cout << "\n";
                }

                break;
            }

            // ---------- EXIT ----------
            case 3:
            {
                cout << "\nProgram terminated.\n";
                break;
            }

            // ---------- INVALID CHOICE ----------
            default:
            {
                cout << "\nInvalid choice. Try again.\n";
            }
        }

    } while(choice != 3);

    return 0;
}
