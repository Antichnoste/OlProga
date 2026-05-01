#include <algorithm>
#include <climits>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using ll = long long;
using namespace std;

constexpr int INF = INT_MAX;

// Определяет вес карты по её символу
int number(char card) {
    return (card == '0') ? -1 : 1; // -1 для чёрной масти, 1 для красной
}

// Проверяет допустимость перехода между состояниями
bool chek(int a, int b) {
    if (a == 0 && (b == 1 || b == -1)) {
        return true;
    }
    if (b == 0 && (a == 1 || a == -1)) {
        return true;
    }

    return false;
}

int main() {
    int n;
    string s1, s2;
    cin >> n >> s1 >> s2;

    vector<vector<int>> dp(n + 1, vector<int>(n + 1, INF));
    dp[0][0] = 0;

    queue<pair<int, int>> q;
    q.push({0, 0});

    vector<vector<char>> p(n + 1, vector<char>(n + 1, 0));
    p[0][0] = '-';

    while (!q.empty()) {
        int i = q.front().first; // Строки
        int j = q.front().second; // Столбцы
        q.pop();

        // Переход по карте из второй колоды (движение вправо)
        if (j < n) {
            int new_value = dp[i][j] + number(s2[j]);
            if (new_value < dp[i][j + 1] && chek(dp[i][j], new_value)) {
                dp[i][j + 1] = new_value;
                q.push({i, j + 1});
                p[i][j + 1] = 'l'; // 'l' - движение left (из второй колоды)
            }
        }

        // Переход по карте из первой колоды (движение вниз)
        if (i < n) {
            int new_value = dp[i][j] + number(s1[i]);
            if (new_value < dp[i + 1][j] && chek(dp[i][j], new_value)) {
                dp[i + 1][j] = new_value;
                q.push({i + 1, j});
                p[i + 1][j] = 'u'; // 'u' - движение up (из первой колоды)
            }
        }
    }

    if (p[n][n] == 0) {
        cout << "Impossible";
    } else {
        vector<int> ans;

        for (pair<int, int> cur = {n, n}; p[cur.first][cur.second] != '-';) {
            if (p[cur.first][cur.second] == 'l') {
                ans.push_back(2);
                cur.second--;
            } else {
                ans.push_back(1);
                cur.first--;
            }
        }
        reverse(ans.begin(), ans.end());
        for (int i : ans) {
            cout << i;
        }
    }

    return 0;
}
