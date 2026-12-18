#include <iostream>
#include <algorithm>

using namespace std;

int n;
int arr[20][20];
int dir[20][20];

int dx[8] = {-1, -1, 0, 1, 1, 1, 0, -1};
int dy[8] = {0, 1, 1, 1, 0, -1, -1, -1};

int ans = 0;

void dfs(int x, int y, int cnt) {

    ans = max(ans, cnt);

    int d = dir[x][y];

    int nx = x + dx[d];
    int ny = y + dy[d];

    while (nx >= 0 && nx < n && ny >= 0 && ny < n) {

        if (arr[nx][ny] > arr[x][y]) {
            dfs(nx, ny, cnt + 1);
        }

        nx += dx[d];
        ny += dy[d];
    }
}

int main() {

    cin >> n;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> arr[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> dir[i][j];
            dir[i][j]--;
        }
    }

    int r, c;
    cin >> r >> c;

    r--;
    c--;

    dfs(r, c, 0);

    cout << ans;

    return 0;
}