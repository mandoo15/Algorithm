#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int n, ans = 0;
int grid[20][20];
int visit[20][20];

vector<pair<int, int>> bomb;

// 폭발 유형별 상대 좌표 (중심 포함)
int dx[3][5] = {
    {-2, -1, 0, 1, 2},
    {-1, 0, 0, 0, 1},
    {-1, -1, 0, 1, 1}
};

int dy[3][5] = {
    {0, 0, 0, 0, 0},
    {0, -1, 0, 1, 0},
    {-1, 1, 0, -1, 1}
};

bool inRange(int x, int y) {
    return x >= 0 && x < n && y >= 0 && y < n;
}

void dfs(int level) {
    if (level == bomb.size()) {
        int cnt = 0;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (visit[i][j] > 0) cnt++;
            }
        }

        ans = max(ans, cnt);
        return;
    }

    int x = bomb[level].first;
    int y = bomb[level].second;

    for (int type = 0; type < 3; type++) {

        // 폭발 범위 표시
        for (int k = 0; k < 5; k++) {
            int nx = x + dx[type][k];
            int ny = y + dy[type][k];

            if (inRange(nx, ny)) {
                visit[nx][ny]++;
            }
        }

        dfs(level + 1);

        // 백트래킹
        for (int k = 0; k < 5; k++) {
            int nx = x + dx[type][k];
            int ny = y + dy[type][k];

            if (inRange(nx, ny)) {
                visit[nx][ny]--;
            }
        }
    }
}

int main() {
    cin >> n;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];

            if (grid[i][j] == 1) {
                bomb.push_back({i, j});
            }
        }
    }

    dfs(0);

    cout << ans;

    return 0;
}