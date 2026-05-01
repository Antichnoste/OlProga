#include <deque>
#include <iostream>
#include <set>
#include <vector>

using namespace std;

int main() {
    deque<int> P;
    int n = 1; // кол-во вершин в дереве

    for (int num; cin >> num;) {
        P.push_back(num - 1);
        n++;
    }

    vector<int> degree(n, 1);
    for (int i = 0; i < n - 1; i++) {
        ++degree[P[i]];
    }

    degree[P[n - 2]]--; // Так как почему-то в условии задачи удаляются вершины не до 2 оставщихся, а до одной

    set<int> leaves; // просто наши листья
    for (int i = 0; i < n; i++) {
        if (degree[i] == 1) {
            leaves.insert(i);
        }
    }

    vector<set<int>> tree(n);

    for (int i = 0; i < n - 1; i++) {
        int leaf = *leaves.begin();
        leaves.erase(leaves.begin());

        int v = P[i];
        tree[leaf].insert(v);
        tree[v].insert(leaf);

        if (--degree[v] == 1) {
            leaves.insert(v);
        }
    }

    for (int i = 0; i < n; i++) {
        cout << i + 1 << ": ";
        for (auto j : tree[i]) {
            cout << j + 1 << " ";
        }
        cout << endl;
    }

    return 0;
}
