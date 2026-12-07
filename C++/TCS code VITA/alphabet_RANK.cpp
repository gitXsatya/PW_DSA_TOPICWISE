#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <cctype>
using namespace std;

struct Cell
{
    char letter;
    int mirrorBad, waterBad;
};

char mirrorOf(char c)
{
    string self = "AHIMOTUVWXYovwx";
    if (self.find(c) != string::npos)
        return c;
    if (c == 'b')
        return 'd';
    if (c == 'd')
        return 'b';
    if (c == 'p')
        return 'q';
    if (c == 'q')
        return 'p';
    return 0;
}

char waterOf(char c)
{
    string self = "BCDEHIOXox";
    if (self.find(c) != string::npos)
        return c;
    if (c == 'P')
        return 'b';
    if (c == 'b')
        return 'P';
    if (c == 'd')
        return 'q';
    if (c == 'q')
        return 'd';
    if (c == 'M')
        return 'W';
    if (c == 'W')
        return 'M';
    if (c == 'p')
        return 'b';
    return 0;
}

Cell reflect(Cell cell, int kind)
{
    char m = kind == 1 ? mirrorOf(cell.letter) : waterOf(cell.letter);
    if (m)
        cell.letter = m;
    else if (kind == 1)
        cell.mirrorBad ^= 1;
    else
        cell.waterBad ^= 1;
    return cell;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int R, C;
    cin >> R >> C;

    vector<vector<Cell>> grid(R, vector<Cell>(C));
    bool bad = false;

    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
        {
            string token;
            cin >> token;

            if (token.size() != 1 || !isalpha((unsigned char)token[0]))
            {
                bad = true;
                token = "A";
            }

            grid[i][j] = {token[0], 0, 0};
        }

    int K;
    cin >> K;

    if (bad)
    {
        cout << -1 << "\n";
        return 0;
    }

    for (int step = 0; step < K; step++)
    {
        int rows = grid.size(), cols = grid[0].size();
        int type = step % 4;

        if (type == 0 || type == 2)
        {
            vector<vector<Cell>> next(rows, vector<Cell>(cols * 2));
            int origin = type == 0 ? 0 : cols;
            int copy = type == 0 ? cols : 0;

            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                {
                    next[i][origin + j] = grid[i][j];
                    next[i][copy + j] = reflect(grid[i][cols - 1 - j], 1);
                }

            grid = next;
        }
        else
        {
            vector<vector<Cell>> next(rows * 2, vector<Cell>(cols));
            int origin = type == 1 ? 0 : rows;
            int copy = type == 1 ? rows : 0;

            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                {
                    next[origin + i][j] = grid[i][j];
                    next[copy + i][j] = reflect(grid[rows - 1 - i][j], 2);
                }

            grid = next;
        }
    }

    int rows = grid.size(), cols = grid[0].size();
    vector<vector<double>> mat(rows, vector<double>(cols));

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            mat[i][j] = (grid[i][j].mirrorBad || grid[i][j].waterBad) ? 1.0 : 0.0;

    int rank = 0;
    const double eps = 1e-9;

    for (int col = 0; col < cols && rank < rows; col++)
    {
        int pivot = rank;

        for (int i = rank; i < rows; i++)
            if (fabs(mat[i][col]) > fabs(mat[pivot][col]))
                pivot = i;

        if (fabs(mat[pivot][col]) < eps)
            continue;

        swap(mat[pivot], mat[rank]);

        for (int i = rank + 1; i < rows; i++)
        {
            double factor = mat[i][col] / mat[rank][col];

            if (fabs(factor) < eps)
                continue;

            for (int j = col; j < cols; j++)
                mat[i][j] -= factor * mat[rank][j];
        }

        rank++;
    }

    cout << rank << "\n";
    return 0;
}