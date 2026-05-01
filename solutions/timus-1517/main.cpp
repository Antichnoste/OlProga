#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

using ll = long long;
using namespace std;

constexpr int P1 = 31; // Первое основание для хэша
constexpr int P2 = 53; // Второе основание для хэша
constexpr int MAX_LEN = 1e5 + 10; // Максимальная длина строки
constexpr ll MOD = 1e9 + 7; // Модуль для хэшей

class Hash {
private:
    struct HashPair {
        ll h1, h2;

        bool operator==(const HashPair& other) const {
            return h1 == other.h1 && h2 == other.h2;
        }
    }; // Просто ячейка, которая хранит два хэша от разных оснований

    struct HashPairHasher {
        int operator()(const HashPair& hp) const {
            return hp.h1 * 2654435761U + hp.h2;
        }
    }; // правило, по которому мы по получаем общий хэш от двух разных хэшей

    static const vector<ll>& getPowers1() {
        static const vector<ll> powers = []{
            vector<ll> p(MAX_LEN);
            p[0] = 1;
            for (int i = 1; i < MAX_LEN; ++i) {
                p[i] = (p[i-1] * P1) % MOD;
            }
            return p;
        }();
        return powers;
    } /* статическая функция, которая работает только один раз при создании первого экземпляра класса с ленивой инициализацией
                                                  и возвращает указатель на массив содержащий степени первого основания P1 = 31 по модулю MOD = 1e9 + 7*/

    static const vector<ll>& getPowers2() {
        static const vector<ll> powers = []{
            vector<ll> p(MAX_LEN);
            p[0] = 1;
            for (int i = 1; i < MAX_LEN; ++i) {
                p[i] = (p[i-1] * P2) % MOD;
            }
            return p;
        }();
        return powers;
    }/* статическая функция, которая работает только один раз при создании первого экземпляра класса с ленивой инициализацией
                                                  и возвращает указатель на массив содержащий степени второго основания P2 = 53 по модулю MOD = 1e9 + 7*/

    vector<ll> prefix1, prefix2; // массивы префиксных хэш-значений
    string str;
    const vector<ll>& powers1;
    const vector<ll>& powers2;

public:
    Hash(const string& s) : str(s), powers1(getPowers1()), powers2(getPowers2()) {
        int n = s.size();
        prefix1.resize(n + 1, 0);
        prefix2.resize(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            ll c = s[i] - 'A' + 1;
            // prefix[i+1] - это хеш префикса длины (i+1) == хэш строки s[0..i] -- ЭТО ВАЖНО ПОМНИТЬ!!
            prefix1[i+1] = (prefix1[i] + c * powers1[i]) % MOD;
            prefix2[i+1] = (prefix2[i] + c * powers2[i]) % MOD;
        }
    }

    HashPair getHash(int l, int r) const {
        ll h1 = (prefix1[r+1] - prefix1[l] + MOD) % MOD; // тут мы добавляем MOD, чтобы разность не была отрицательной, на взятие по модулю это не влияет
        h1 = (h1 * powers1[MAX_LEN - 1 - l]) % MOD; // тут надо (MAX_LEN - 1) так как мы приводим хэш к единой степени (MAX_LEN + (r - l)), а если взять только MAX_LEN, то произойдёт переполнение

        ll h2 = (prefix2[r+1] - prefix2[l] + MOD) % MOD;
        h2 = (h2 * powers2[MAX_LEN - 1 - l]) % MOD;

        return HashPair(h1, h2);
    }

    int length() const { return str.size(); } // Возвращает длину строки, по которой мы считаем хэш-функцию

    /**
     * Функция поиска подстроки максимальной длины в двух строках на основе бинпоиска
     */
    static string findMaxCommonSubstring(const Hash& h1, const Hash& h2) {
        int low = 0;
        int high = min(h1.length(), h2.length());
        int best_len = 0;
        int pos = -1;

        while (low <= high) {
            int mid = (low + high) / 2;
            bool found = false;
            unordered_set<HashPair, HashPairHasher> hashes;

            // Собираем хэши подстрок h1 длины mid
            for (int i = 0; i <= h1.length() - mid; ++i) {
                hashes.insert(h1.getHash(i, i + mid - 1));
            }

            for (int i = 0; i <= h2.length() - mid; ++i) {
                if (hashes.count(h2.getHash(i, i + mid - 1))) {
                    found = true;
                    pos = i;
                    best_len = mid;
                    break;
                }
            }

            if (found) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        if (best_len > 0) {
            return h2.str.substr(pos, best_len);
        }
        return "";
    }
};

int main() {
    int n;
    string s1, s2;
    cin >> n >> s1 >> s2;

    Hash h1(s1), h2(s2);
    cout << Hash::findMaxCommonSubstring(h1, h2);

    return 0;
}
