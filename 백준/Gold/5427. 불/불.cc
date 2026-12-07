#include <iostream>
#include <cstring>
#include <algorithm>
#include <queue>

#define MAX 1001
#define WALL '#'
#define FIRE '*'
#define EMPTY '.'
using namespace std;

int t, w, h;
string map[MAX];
int sgr, sgc, ans;
int dr[4] = { 0, 0, -1, 1 };
int dc[4] = { -1, 1, 0, 0 };
int fvisit[MAX][MAX], sgvisit[MAX][MAX];

void init() {
    ans = 0;
    memset(fvisit, 0, sizeof(fvisit));
    memset(sgvisit, 0, sizeof(sgvisit));
}
bool boundary_check(int r, int c) {
    if (r < 0 || r >= h || c < 0 || c >= w) 
        return false;
    return true;
}
void fire() {
    queue<pair<int, int>> q;

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            if (map[i][j] != FIRE) continue;
            fvisit[i][j] = 1;
            q.push({ i, j });
        }
    }

    while (!q.empty()) {
        int nowr = q.front().first;
        int nowc = q.front().second;
        q.pop();

        for (int d = 0; d < 4; d++) {
            int nextr = nowr + dr[d];
            int nextc = nowc + dc[d];

            if (!boundary_check(nextr, nextc)) continue;
            if (map[nextr][nextc] != EMPTY) continue;
            if (fvisit[nextr][nextc]) continue;

            fvisit[nextr][nextc] = fvisit[nowr][nowc] + 1;
            q.push({ nextr, nextc });
        }
    }
}
void escape() {
    queue<pair<int, int>> q;
    q.push({ sgr, sgc });
    sgvisit[sgr][sgc] = 1;

    while (!q.empty()) {
        int nowr = q.front().first;
        int nowc = q.front().second;
        q.pop();

        if (nowr == 0 || nowr == h - 1 || nowc == 0 || nowc == w - 1) {
            ans = sgvisit[nowr][nowc];
            break;
        }

        for (int d = 0; d < 4; d++) {
            int nextr = nowr + dr[d];
            int nextc = nowc + dc[d];

            if (!boundary_check(nextr, nextc)) continue;
            if (map[nextr][nextc] != EMPTY) continue;
            if (sgvisit[nextr][nextc]) continue;
            if (sgvisit[nowr][nowc] + 1 >= fvisit[nextr][nextc] && fvisit[nextr][nextc]) continue;

            sgvisit[nextr][nextc] = sgvisit[nowr][nowc] + 1;
            q.push({ nextr, nextc });
        }
    }
}
void answer() {
    if (ans == 0) {
        cout << "IMPOSSIBLE\n";
    }
    else {
        cout << ans << "\n";
    }
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> t;
    while (t--) {
        cin >> w >> h;
        for (int i = 0; i < h; i++) {
            cin >> map[i];

            for (int j = 0; j < w; j++) {
                if (map[i][j] == '@') {
                    sgr = i, sgc = j;
                    map[i][j] = '.';
                }
            }
        }

        fire();
        escape();
        answer();

        init();
    }
    return 0;
}