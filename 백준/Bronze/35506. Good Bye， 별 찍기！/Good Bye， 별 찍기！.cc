#include <iostream>
using namespace std;

int N;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> N;

    int space = N;
    for (int i = 2 * N; i > 0; i--) {
        for (int j = 1; j <= 2 * N; j++) {
            if (i == j) cout << "*";
            else cout << " ";
        }
        cout << " ";

        if (i > N) {
            for (int j = 1; j <= N; j++) {
                if (j == space) cout << "*";
                else cout << " ";
            }
        }
        else {
            for (int j = 0; j < N; j++) {
                if (j == space) cout << "*";
                else cout << " ";
            }
        }
        cout << " ";

        if (i > N) {
            for (int j = 0; j < N; j++) {
                if (j == N - space) cout << "*";
                else cout << " ";
            }
            space -= 1;
        }
        else {
            for (int j = 1; j <= N; j++) {
                if (j == N - space) cout << "*";
                else cout << " ";
            }
            space += 1;
        }

        cout << "\n";
    }

    return 0;
}