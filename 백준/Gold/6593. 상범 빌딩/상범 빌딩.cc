#include <iostream>
#include <cstring>
#include <queue>

#define MAX 31
#define WALL '#'
#define EMPTY '.'
using namespace std;

int L, R, C;
int dr[6] = { 0, 0, 0, 0, -1, 1 };
int dc[6] = { 0, 0, -1, 1, 0, 0 };
int dh[6] = { -1, 1, 0, 0, 0, 0 };
string map[MAX][MAX];

struct pos {
    int h, r, c;
};
pos s, e;

bool boundary_check(int h, int r, int c) {
    if (h < 0 || h >= L || r < 0 || r >= R || c < 0 || c >= C)
        return false;
    return true;
}
void bfs() {
    int visit[MAX][MAX][MAX];
    memset(visit, 0, sizeof(visit));
    queue<pos> q;
    q.push({ s.h, s.r, s.c });
    visit[s.h][s.r][s.c] = 1;

    while (!q.empty()) {
        pos now = q.front();
        q.pop();

        if (now.h == e.h && now.r == e.r && now.c == e.c) {
            cout << "Escaped in " << visit[e.h][e.r][e.c] - 1 << " minute(s).\n";
            return;
        }

        for (int d = 0; d < 6; d++) {
            pos next;
            next.h = now.h + dh[d];
            next.r = now.r + dr[d];
            next.c = now.c + dc[d];

            if (!boundary_check(next.h, next.r, next.c)) continue;
            if (map[next.h][next.r][next.c] == WALL) continue;
            if (visit[next.h][next.r][next.c]) continue;
            
            visit[next.h][next.r][next.c] = visit[now.h][now.r][now.c] + 1;
            q.push(next);
        }
    }

    cout << "Trapped!\n";
    return;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    while (1) {
        cin >> L >> R >> C;
        if (L == 0 && R == 0 && C == 0) {
            break;
        }

        for (int i = 0; i < L; i++) {
            for (int j = 0; j < R; j++) {
                cin >> map[i][j];
                for (int k = 0; k < C; k++) {
                    if (map[i][j][k] == 'S') {
                        s.h = i, s.r = j, s.c = k;
                    }
                    else if (map[i][j][k] == 'E') {
                        e.h = i, e.r = j, e.c = k;
                    }
                }
            }
        }

        bfs();
    }
    return 0;
}