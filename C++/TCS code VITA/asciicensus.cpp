#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int rows, cols;
    cin >> rows >> cols;

    vector<string> grid(rows);
    for (auto &line : grid)
        cin >> line;

    vector<pair<int, int>> people;

    for (int r = 1; r < rows - 1; ++r) {
        for (int c = 1; c < cols - 1; ++c) {
            if (grid[r - 1][c] == 'O' &&
                grid[r][c - 1] == '/' &&
                grid[r][c] == '|' &&
                grid[r][c + 1] == '\\' &&
                grid[r + 1][c - 1] == '/' &&
                grid[r + 1][c] == '.' &&
                grid[r + 1][c + 1] == '\\') {
                people.emplace_back(r, c);
            }
        }
    }

    vector<vector<int>> rowPrefix(rows, vector<int>(cols + 1));
    vector<vector<int>> colPrefix(cols, vector<int>(rows + 1));

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            rowPrefix[r][c + 1] = rowPrefix[r][c] +
                (grid[r][c] != '-' && grid[r][c] != '+');
        }
    }

    for (int c = 0; c < cols; ++c) {
        for (int r = 0; r < rows; ++r) {
            colPrefix[c][r + 1] = colPrefix[c][r] +
                (grid[r][c] != '|' && grid[r][c] != '+');
        }
    }

    vector<bool> inside(people.size(), false);

    for (int top = 0; top < rows; ++top) {
        for (int left = 0; left < cols; ++left) {
            if (grid[top][left] != '+')
                continue;

            for (int bottom = top + 2; bottom < rows; ++bottom) {
                if (grid[bottom][left] != '+')
                    continue;

                for (int right = left + 2; right < cols; ++right) {
                    if (grid[top][right] != '+' || grid[bottom][right] != '+')
                        continue;

                    bool clear =
                        rowPrefix[top][right + 1] - rowPrefix[top][left] == 0 &&
                        rowPrefix[bottom][right + 1] - rowPrefix[bottom][left] == 0 &&
                        colPrefix[left][bottom + 1] - colPrefix[left][top] == 0 &&
                        colPrefix[right][bottom + 1] - colPrefix[right][top] == 0;

                    if (!clear)
                        continue;

                    for (int i = 0; i < (int)people.size(); ++i) {
                        auto [r, c] = people[i];

                        if (top < r - 1 && r + 1 < bottom &&
                            left < c - 1 && c + 1 < right) {
                            inside[i] = true;
                        }
                    }
                }
            }
        }
    }

    int answer = 0;
    for (bool found : inside)
        answer += found;

    cout << answer << '\n';
    return 0;
}