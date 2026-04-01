#include <cstdio>
#include <iostream>
using namespace std;

struct Treap {
    struct Node { int key; unsigned prior; int l; int r; };
    static const int MAXN = 600000; // >= max operations
    static Node t[MAXN];
    int root = 0, sz = 0;
    unsigned long long seed = 88172645463393265ull;

    inline unsigned rnd() {
        seed ^= seed << 7;
        seed ^= seed >> 9;
        seed ^= seed << 8;
        return (unsigned)(seed & 0xffffffffu);
    }

    void rot_left(int &p) {
        int q = t[p].r;
        t[p].r = t[q].l;
        t[q].l = p;
        p = q;
    }
    void rot_right(int &p) {
        int q = t[p].l;
        t[p].l = t[q].r;
        t[q].r = p;
        p = q;
    }

    void insert(int &p, int key) {
        if (!p) {
            p = ++sz; t[p].key = key; t[p].prior = rnd(); t[p].l = t[p].r = 0; return;
        }
        if (key < t[p].key) {
            insert(t[p].l, key);
            if (t[t[p].l].prior > t[p].prior) rot_right(p);
        } else if (key > t[p].key) {
            insert(t[p].r, key);
            if (t[t[p].r].prior > t[p].prior) rot_left(p);
        }
    }

    void erase(int &p, int key) {
        if (!p) return;
        if (key < t[p].key) erase(t[p].l, key);
        else if (key > t[p].key) erase(t[p].r, key);
        else {
            if (!t[p].l && !t[p].r) p = 0;
            else if (!t[p].l) p = t[p].r;
            else if (!t[p].r) p = t[p].l;
            else {
                if (t[t[p].l].prior > t[t[p].r].prior) { rot_right(p); erase(t[p].r, key); }
                else { rot_left(p); erase(t[p].l, key); }
            }
        }
    }

    bool empty() const { return root == 0; }

    bool succ(int x, int &ans) const { // min key > x
        int p = root; bool ok = false; int best = 0;
        while (p) {
            if (t[p].key > x) { best = t[p].key; ok = true; p = t[p].l; }
            else p = t[p].r;
        }
        if (ok) ans = best; return ok;
    }
    bool pred(int x, int &ans) const { // max key < x
        int p = root; bool ok = false; int best = 0;
        while (p) {
            if (t[p].key < x) { best = t[p].key; ok = true; p = t[p].r; }
            else p = t[p].l;
        }
        if (ok) ans = best; return ok;
    }

    void add(int key) { insert(root, key); }
    void remove(int key) { erase(root, key); }
};

Treap::Node Treap::t[Treap::MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; if (!(cin >> n)) return 0;
    Treap tp; int pos = 0; int dir = +1; // +1 up, -1 down

    for (int i = 0; i < n; ++i) {
        string op; cin >> op;
        if (op == "add") {
            int x; cin >> x; tp.add(x);
        } else if (op == "cancel") {
            int x; cin >> x; tp.remove(x);
        } else if (op == "action") {
            if (!tp.empty()) {
                int v;
                if (dir == +1) {
                    if (tp.succ(pos, v)) { pos = v; tp.remove(v); }
                    else { dir = -1; if (tp.pred(pos, v)) { pos = v; tp.remove(v); } }
                } else {
                    if (tp.pred(pos, v)) { pos = v; tp.remove(v); }
                    else { dir = +1; if (tp.succ(pos, v)) { pos = v; tp.remove(v); } }
                }
            }
        } else { // locate
            cout << pos << '\n';
        }
    }
    return 0;
}
