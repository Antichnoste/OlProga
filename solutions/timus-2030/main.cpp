#include <iostream>
#include <queue>
#include <vector>

#define ll long long
constexpr ll INF = 1e9;
ll const MOD = 1e9 + 7;
using namespace std;

struct childs {
    ll max;
    ll min;

    childs() {
        this->max = -1;
        this->min = INF;
    }
};

vector<ll> ren; // если i - номер вершины из условия, то ren[i] - номер после переобозначения
vector<childs> child; // массив детей после переобозначения вершин
vector<ll> p; // массив предков

// bfs нужен для переобазначения вершин
void bfs(ll n, vector<vector<ll>>& g) {
    ll nv = 1; // индекс, по которому мы будем переобозначать вершины графа

    queue<ll> q; // очередь для работы bfs
    q.push(0);

    p[0] = -1;

    vector<bool> used(n, false); // массив посещённых уже вершин
    used[0] = true;

    while (!q.empty() && nv < n) {
        ll v = q.front(); q.pop();

        for (ll i : g[v]) {
            if (!used[i] && nv < n) {
                used[i] = true;
                q.push(i);
                ren[i] = nv;
                p[nv] = ren[v];
                child[ren[v]].min = min(child[ren[v]].min, nv);
                child[ren[v]].max = max(child[ren[v]].max, nv);
                nv++;
            }
        }
    }
}

struct Segment_tree {
    struct Node {
        ll value;
        ll modifier;
        ll l, r;

        Node* parent = nullptr;
        Node* left_child = nullptr;
        Node* right_child = nullptr;

        Node() {
            this->value = 0;
            this->l = -1;
            this->r = INF;
            this->modifier = 0;
        }

        Node(ll l, ll r) : Node() {
            this->l = l;
            this->r = r;
        }
    };

    ll size;
    Node* root;

    Segment_tree(vector<ll>& a) {
        this->size = a.size();
        this->root = build(a, 0, size - 1, nullptr);
    }

    Node* build(vector<ll>& a, ll l, ll r, Node* parent) {
        Node* node = new Node(l, r);
        node->parent = parent;

        if (l == r) {
            node->value = a[l];
        } else {
            ll mid = (l + r) / 2;
            node->left_child = build(a, l, mid, node);
            node->right_child = build(a, mid + 1, r, node);
            node->value = node->left_child->value + node->right_child->value;
        }
        return node;
    }

    ll print(ll idx){
        return print(root, idx);
    }

    ll print(Node* node, ll idx) {
        if (node == nullptr) {
            return -1; // если мы попали в отсутствющую ссылку, то мы проиграли
        }

        if (node->l == node->r) { // это значит что я на нижнем уровне ДО
            return node->value;
        }

        ll mid = (node->l + node->r) / 2;
        push(node);

        if (idx <= mid) {
            return print(node->left_child, idx);
        } else {
            return print(node->right_child, idx);
        }
    }

    void update(ll l, ll r, ll new_val) {
        update(root, l, r, new_val);
    }

    void update(Node* node, ll l, ll r, ll new_val) {
        if (node->r < l || node->l > r) {
            return;
        }

        if (l <= node->l && node->r <= r) {
            node->value = (node->value + new_val * (node->r - node->l + 1)) % MOD;
            node->modifier = (node->modifier + new_val) % MOD;
            return;
        }

        push(node);
        update(node->left_child, l, r, new_val);
        update(node->right_child, l, r, new_val);

        node->value = (node->value + (node->left_child->value + node->right_child->value) % MOD) % MOD;
    }

    void push(Node* node) {
        if (node->modifier != 0) {
            ll mid = (node->l + node->r) / 2;
            if (node->left_child != nullptr) {
                node->left_child->modifier = (node->left_child->modifier + node->modifier) % MOD;
                node->left_child->value = (node->left_child->value + node->modifier * (mid - node->l + 1)) % MOD;
            }

            if (node->right_child != nullptr) {
                node->right_child->modifier = (node->right_child->modifier + node->modifier) % MOD;
                node->right_child->value = (node->right_child->value + node->modifier * (node->r - mid)) % MOD;
            }

            node->modifier = 0;
        }
    }
};

int main() {
    ll n; // кол-во вершин
    cin >> n;

    // Запоминаем кол-во информации в каждом компьютере изначально
    vector<ll> dist(n, 0);
    for (ll i = 0; i < n; i++) {
        cin >> dist[i];
    }

    // Заполняем список смежности нашего графа
    vector<vector<ll>> g(n);
    for (ll i = 0; i < n - 1; i++) {
        ll a, b;
        cin >> a >> b;
        a--;
        b--;

        g[a].push_back(b);
        g[b].push_back(a);
    }

    ren.resize(n, 0);
    p.resize(n);
    child.resize(n);

    bfs(n, g);

    // Функция для переименования dist с учётом нового обозначения вершин посредством массива ren (renaming)
    vector<ll> new_dist(n, 0);
    for (ll i = 0; i < n; i++) {
        new_dist[ren[i]] = dist[i];
    }

    // Надо написать ДО на получившемся дереве
    Segment_tree tree(new_dist);

    ll t, kom, node;
    ll name = 0;
    cin >> t;

    while (t--) {
        cin >> kom >> node;

        name = ren[node - 1];

        if (kom == 1) {
            ll val = tree.print(name);
            if (p[name] != -1) {
                tree.update(p[name], p[name], val);
            }
            if (child[name].min != INF && child[name].max != -1) {
                tree.update(child[name].min, child[name].max, val);
            }
        } else {
            cout << tree.print(name) % MOD << '\n';
        }
    }

    return 0;
}
