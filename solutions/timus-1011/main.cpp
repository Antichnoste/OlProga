#include <algorithm>
#include <cmath>
#include <deque>
#include <iostream>
#include <set>
#include <vector>

#define ll long long
using namespace std;

int main() {
    double p, q;

    cin >> p >> q;

    double eps = 0.000001; // Тут мы вычитаем eps так как
    p += eps;              //"строго более P%, но строго менее Q%"
    q -= eps;

    p /= 100;
    q /= 100;

    for (int n = 2;; n++) {
        int k_min = floor(n * p) + 1;
        int k_max = ceil(n * q) - 1;

        if (k_min <= k_max) {
            cout << n;
            break;
        }
    }

    return 0;
}
