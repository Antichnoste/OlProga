//
// Created by karag on 04.08.2025.
//

#include <iostream>
#include "The_Most_Difficult_Number.h"

#include <cmath>
#include <deque>
#include <set>
#include <vector>
#define ll long long
using namespace std;

vector<int> primes = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};

ll max_num = 1;
int max_divisors = 1;

void find_max(ll n, ll current, int divisors, int index, int last_power) {
    if (divisors > max_divisors || (divisors == max_divisors && current < max_num)) {
        max_divisors = divisors;
        max_num = current;
    }

    for (int e = 1; e <= last_power; e++) { // Это важно чтобы мы перебирали только числа, у которых чем больше простой делитель, тем меньше степень вхождения в ответ
        // e - это степень простого, которого мы пытаемся добавить в current

        if (current > n / primes[index]) {
            break; // тут мы брейкаемся потому что нам не нужно домножать на число, которое делает наш ответ больше чем n
        }

        current *= primes[index];
        find_max(n, current, divisors * (e + 1), index + 1, e); // по сути я просто генерирую всевозможные числа перемножая простые числа из prime, но
        // 1) степени всех простых ограничены 100 и чем больше простой делитель, тем меньше кол-во вхождений его в ответ
        // 2) использую backtracking (когда дохожу до того момента, когда уже некуда увеличивать - откатываюсь до момента где "вроде" можно сделать лучше)
    }
}

void the_most_difficult_number() {
    int t;
    cin >> t;
    while (t--) {
        ll n;
        cin >> n;
        max_num = 0;
        max_divisors = 0;
        find_max(n,1, 1, 0, 100);
        cout << max_num << " " << max_divisors << "\n";
    }
}
