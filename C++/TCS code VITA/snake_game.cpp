#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <algorithm>
using namespace std;

struct State {
    vector<int> body;
    int food, keys, poison;
    int dir, forced, phase;

    bool operator==(const State &s) const {
        return body == s.body && food == s.food &&
               keys == s.keys && poison == s.poison &&
               dir == s.dir && forced == s.forced &&
               phase == s.phase;
    }
};

struct Hash {
    size_t operator()(const State &s) const {
        size_t h = 0;
        auto mix = [&](size_t x) {
            h ^= x + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        };

        for (int x : s.body) mix(x + 1);
        mix(s.food);
        mix(s.keys);
        mix(s.poison);
        mix(s.dir + 1);
        mix(s.forced);
        mix(s.phase);
        return h;
    }
};

struct Node {
    long long energy;
    int moves;
    State s;
};

struct Compare {
    bool operator()(const Node &a, const Node &b) const {
        if (a.energy != b.energy)
            return a.energy > b.energy;
        return a.moves > b.moves;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C, period;
    cin >> R >> C >> period;

    int straightCost, turnCost, mudCost;
    cin >> straightCost >> turnCost >> mudCost;

    vector<string> grid(R);
    for (int i = 0; i < R; i++)
        cin >> grid[i];

    int k;
    cin >> k;

    vector<int> body(k);

    for (int i = 0; i < k; i++) {
        int r, c;
        cin >> r >> c;
        body[i] = (r - 1) * C + (c - 1);
    }

    int totalFood = 0, totalPoison = 0;
    vector<vector<int>> foodId(R, vector<int>(C, -1));
    vector<vector<int>> poisonId(R, vector<int>(C, -1));

    int keyCell[3] = {-1, -1, -1};
    int exitCell = -1;

    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            char ch = grid[i][j];

            if (ch == 'f')
                foodId[i][j] = totalFood++;

            if (ch == 'p')
                poisonId[i][j] = totalPoison++;

            if (ch >= 'a' && ch <= 'c')
                keyCell[ch - 'a'] = i * C + j;

            if (ch == 'E')
                exitCell = i * C + j;
        }
    }

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    int initialDir = -1;

    int hr = body[0] / C, hc = body[0] % C;
    int br = body[1] / C, bc = body[1] % C;

    for (int d = 0; d < 4; d++) {
        if (hr - br == dr[d] && hc - bc == dc[d])
            initialDir = d;
    }

    State start;
    start.body = body;
    start.food = 0;
    start.keys = 0;
    start.poison = 0;
    start.dir = initialDir;
    start.forced = 0;
    start.phase = 0;

    unordered_map<State, pair<long long, int>, Hash> dist;

    priority_queue<Node, vector<Node>, Compare> pq;

    dist[start] = {0, 0};
    pq.push({0, 0, start});

    while (!pq.empty()) {
        Node cur = pq.top();
        pq.pop();

        auto it = dist.find(cur.s);

        if (it == dist.end() ||
            it->second.first != cur.energy ||
            it->second.second != cur.moves)
            continue;

        int head = cur.s.body[0];

        if (head == exitCell && cur.s.food == (1 << totalFood) - 1) {
            cout << cur.energy << " " << cur.moves << "\n";
            return 0;
        }

        int r = head / C, c = head % C;

        for (int d = 0; d < 4; d++) {
            if (cur.s.dir != -1 && d == (cur.s.dir ^ 1))
                continue;

            if (cur.s.forced > 0 && d != cur.s.dir)
                continue;

            int nr = r + dr[d], nc = c + dc[d];

            if (nr < 0 || nr >= R || nc < 0 || nc >= C)
                continue;

            char ch = grid[nr][nc];
            int target = nr * C + nc;

            if (ch == '#')
                continue;

            if (ch >= 'A' && ch <= 'C') {
                int key = ch - 'A';

                if (keyCell[key] == -1 ||
                    !(cur.s.keys & (1 << key)))
                    continue;
            }

            int nextPhase = (cur.s.phase + 1) % period;

            if (ch >= '0' && ch <= '3') {
                if ((ch - '0') == nextPhase)
                    continue;
            }

            int fbit = foodId[nr][nc];
            bool eatingFood = (fbit != -1 &&
                              !(cur.s.food & (1 << fbit)));

            int pbit = poisonId[nr][nc];
            bool eatingPoison = (pbit != -1 &&
                                !(cur.s.poison & (1 << pbit)));

            bool tailMoves = !eatingFood;

            bool collision = false;

            for (int i = 0; i < (int)cur.s.body.size(); i++) {
                if (cur.s.body[i] == target) {
                    if (i == (int)cur.s.body.size() - 1 &&
                        tailMoves)
                        continue;
                    collision = true;
                    break;
                }
            }

            if (collision)
                continue;

            State ns = cur.s;

            ns.body.insert(ns.body.begin(), target);

            if (!eatingFood)
                ns.body.pop_back();

            if (eatingFood)
                ns.food |= (1 << fbit);

            if (ch >= 'a' && ch <= 'c')
                ns.keys |= (1 << (ch - 'a'));

            if (eatingPoison) {
                ns.poison |= (1 << pbit);

                if (ns.body.size() > 2)
                    ns.body.pop_back();

                ns.forced = 2;
            }
            else if (ns.forced > 0)
                ns.forced--;

            ns.dir = d;
            ns.phase = nextPhase;

            long long cost = (cur.s.dir == d)
                             ? straightCost
                             : turnCost;

            if (ch == '~')
                cost += mudCost;

            long long newEnergy = cur.energy + cost;
            int newMoves = cur.moves + 1;

            auto old = dist.find(ns);

            if (old == dist.end() ||
                newEnergy < old->second.first ||
                (newEnergy == old->second.first &&
                 newMoves < old->second.second)) {

                dist[ns] = {newEnergy, newMoves};
                pq.push({newEnergy, newMoves, ns});
            }
        }
    }

    cout << -1 << "\n";
    return 0;
}