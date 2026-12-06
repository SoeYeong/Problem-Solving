#include <iostream>
#include <queue>

#define MAX 502
using namespace std;

int n, m;
int friends[MAX][MAX];
int visit[MAX];
int cnt;

void bfs() {
    queue<int> q;

    for (int i = 1; i <= n; i++) {
        if (friends[1][i]) {
            q.push(i);
            visit[i] = 1;
            cnt++;
        }
    }

    while (!q.empty()) {
        int now = q.front();
        q.pop();
        for (int i = 2; i <= n; i++) {
            if (!friends[now][i]) continue;
            if (visit[i]) continue;
            visit[i] = 1;
            cnt++;
        }
    }
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;
    int a, b;
    for (int i = 0; i < m; i++) {
        cin >> a >> b;
        friends[a][b] = 1;
        friends[b][a] = 1;
    }
    bfs();

    cout << cnt;

    return 0;
}