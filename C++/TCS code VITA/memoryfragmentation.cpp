
#include <iostream>
#include <vector>
using namespace std;

struct Process
{
    int id, start, size;
};

int main()
{
    int n, q;
    cin >> n >> q;

    vector<Process> procs;
    vector<bool> used(201, false);

    while (q--)
    {
        string op;
        cin >> op;

        if (op == "ALLOCATE")
        {
            int id, sz;
            cin >> id >> sz;

            if (used[id])
            {
                int idx = -1;
                for (int i = 0; i < (int)procs.size(); i++)
                {
                    if (procs[i].id == id)
                    {
                        idx = i;
                        break;
                    }
                }

                if (idx != -1)
                {
                    int end = procs[idx].start + procs[idx].size;
                    bool ok = true;

                    for (int i = 0; i < (int)procs.size(); i++)
                    {
                        if (i != idx && procs[i].start >= end &&
                            procs[i].start < end + sz)
                        {
                            ok = false;
                            break;
                        }
                    }

                    if (end + sz > n)
                        ok = false;

                    if (ok)
                        procs[idx].size += sz;
                }
            }
            else
            {
                int pos = 0;
                bool found = false;

                for (int i = 0; i <= n - sz; i++)
                {
                    bool ok = true;

                    for (int j = 0; j < (int)procs.size(); j++)
                    {
                        int l = procs[j].start;
                        int r = l + procs[j].size;

                        if (i < r && i + sz > l)
                        {
                            ok = false;
                            break;
                        }
                    }

                    if (ok)
                    {
                        pos = i;
                        found = true;
                        break;
                    }
                }

                if (found)
                {
                    procs.push_back({id, pos, sz});
                    used[id] = true;
                }
            }
        }
        else if (op == "FREE")
        {
            int id, sz;
            cin >> id >> sz;

            for (int i = 0; i < (int)procs.size(); i++)
            {
                if (procs[i].id == id)
                {
                    if (sz <= procs[i].size)
                    {
                        procs[i].size -= sz;

                        if (procs[i].size == 0)
                        {
                            procs.erase(procs.begin() + i);
                        }
                    }
                    break;
                }
            }
        }
        else if (op == "COMPACT")
        {
            for (int i = 0; i < (int)procs.size(); i++)
            {
                for (int j = i + 1; j < (int)procs.size(); j++)
                {
                    if (procs[j].start < procs[i].start)
                    {
                        swap(procs[i], procs[j]);
                    }
                }
            }

            int pos = 0;
            for (int i = 0; i < (int)procs.size(); i++)
            {
                procs[i].start = pos;
                pos += procs[i].size;
            }
        }
        else if (op == "REPORT")
        {
            int total = 0, largest = 0, blocks = 0;
            vector<bool> mem(n, false);

            for (int i = 0; i < (int)procs.size(); i++)
            {
                for (int j = procs[i].start; j < procs[i].start + procs[i].size; j++)
                {
                    mem[j] = true;
                }
            }

            int cnt = 0;
            for (int i = 0; i < n; i++)
            {
                if (!mem[i])
                {
                    total++;
                    cnt++;
                }
                else
                {
                    if (cnt > 0)
                    {
                        blocks++;
                        largest = max(largest, cnt);
                        cnt = 0;
                    }
                }
            }

            if (cnt > 0)
            {
                blocks++;
                largest = max(largest, cnt);
            }

            cout << total << " " << largest << " " << blocks << "\n";
        }
    }

    return 0;
}
