#include <iostream>
#include <algorithm>
#define MAX 100001
using namespace std;

int T, N, ans = 999999999;
string mbti[MAX];

int distance(string a, string b, string c) {
    int ret = 4;
    for (int i = 0; i < 4; i++) {
        if (a[i] == b[i] && b[i] == c[i]) {
            ret--;
        }
    }
    return 2 * ret;
}
void solution() {
    int dist = 999999999;

    if (N > 32) {
        cout << 0 << "\n";
        return;
    }

    for (int i = 0; i < N - 2; i++) {
        for (int j = i + 1; j < N - 1; j++) {
            for (int k = j + 1; k < N; k++) {
                dist = distance(mbti[i], mbti[j], mbti[k]);
                ans = min(ans, dist);
            }
        }
    }
    cout << ans << "\n";
    ans = 999999999;
}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> T;
    while (T--) {
        cin >> N;
        for (int i = 0; i < N; i++) {
            cin >> mbti[i];
        }

        solution();
    }

    return 0;
}