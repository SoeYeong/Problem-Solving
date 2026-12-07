#include <iostream>
#include <map>
using namespace std;

map<string, int> cards;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    string card;
    int x;

    cin >> N;
    for (int i = 0; i < N; i++) {
        cin >> card >> x;

        cards[card] += x;
    }

    for (auto iter : cards) {
        if (iter.second == 5) {
            cout << "YES";
            return 0;
        }
    }
    cout << "NO";

    return 0;
}