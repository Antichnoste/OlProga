//
// Created by karag on 12.07.2025.
//

#include <iostream>
#include "hierarchy.h"

#include <cmath>
#include <vector>

#define ll long long

using namespace std;

int countMultiples(ll n, ll m, int power_of2) {
    return (m / power_of2) - ((n-1) / power_of2);
}

void hierarchy() {
    ll n,m;

    cin >> n >> m;

    ll al = 0;
    ll an = 0;

    for (ll i = 30; i >= 1; i--) {
        int powerOf2 = 1ll << i; //  = 2 ^ i
        int ci = countMultiples(min(n,m), max(n,m), powerOf2);

        ci -= al;
        int r = m / powerOf2;
        int l = n / powerOf2;

        an += 2 *(i-1) * ci;

        if (m % powerOf2 == 0 && (r % 2 != 0 || r == 0) && ci > 0) {// <-- These are the checks
            an -= (i - 1);
        }
        if (n % powerOf2 == 0 && (l % 2 != 0 || l == 0) && ci > 0) {
            an -= (i - 1);
        }
        al += ci;
    }

    cout << an;
}
