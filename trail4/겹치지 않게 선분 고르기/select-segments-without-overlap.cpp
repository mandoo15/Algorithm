#include <iostream>
#include <algorithm>

using namespace std;

int n, ans = 0, cnt = 0;
int x1[15], x2[15], visit[1001] = {0,};

bool check(int start, int end) {
    bool pos = true;

    for(int i=start; i<=end; i++) {
        if(visit[i] == 1) {
            pos = false;
            break;
        }
    }

    return pos;
}

void dfs(int level) {
    ans = max(ans, cnt);

    for(int i=level; i<n; i++) {
        if(check(x1[i], x2[i])) {
            for(int j=x1[i]; j<=x2[i]; j++) {
                visit[j] = 1;
            }
            cnt++;

            dfs(i + 1);

            cnt--;
            for(int j=x1[i]; j<=x2[i]; j++) {
                visit[j] = 0;
            }
        }
    }
}

int main() {
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> x1[i] >> x2[i];
    }

    dfs(0);

    cout << ans;
    return 0;
}
