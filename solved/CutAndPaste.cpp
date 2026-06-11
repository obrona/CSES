#include <bits/stdc++.h>
using namespace std;

// solution is an implicit treap.
// an implicit treap are treaps whose keys is the 0-based index, i.e # of keys lesser than it.
// implicit treaps can be seen as an array
// where we can cut a range and paste it elsewhere in O(logn).

struct TreapNode {
    inline static mt19937 rng{};

    char c;
    int prior;
    int sz = 1;
    TreapNode *l = nullptr, *r = nullptr;

    TreapNode(char value): c(value), prior(rng()) {}
};

int get_sz(TreapNode *t) {
    return t == nullptr ? 0 : t->sz;
}

void combine(TreapNode *t, TreapNode *l, TreapNode *r) {
    t->l = l;
    t->r = r;
    t->sz = 1 + get_sz(l) + get_sz(r);
}

// < key, >= key
array<TreapNode*, 2> split(TreapNode *t, int key) {
    if (t == nullptr) return {nullptr, nullptr};

    int my_key = get_sz(t->l);
    if (my_key == key) {
        auto l = t->l;
        combine(t, nullptr, t->r);
        return {l, t};
    } else if (my_key < key) {
        auto [l, r] = split(t->r, key - my_key - 1);
        combine(t, t->l, l);
        return {t, r};
    } else {
        auto [l, r] = split(t->l, key);
        combine(t, r, t->r);
        return {l, t};
    }
}

TreapNode* merge(TreapNode* l, TreapNode *r) {
    if (l == nullptr) return r;
    if (r == nullptr) return l;

    if (l->prior >= r->prior) {
        auto l_r = merge(l->r, r);
        combine(l, l->l, l_r);
        return l;
    } else {
        auto r_l = merge(l, r->l);
        combine(r, r_l, r->r);
        return r;
    }
}

char get_val(TreapNode *t, int i) {
    int key = get_sz(t->l);
    if (key == i) {
        return t->c;
    } else if (key < i) {
        return get_val(t->r, i - key - 1);
    } else {
        return get_val(t->l, i);
    }
}

void insert(TreapNode *&t, int i, char c) {
    auto [l, r] = split(t, i);
    t = merge(l, merge(new TreapNode(c), r));
}

void move_range_to_end(TreapNode *&t, int s, int e) {
    auto [l, r] = split(t, e + 1);
    auto [l2, r2] = split(l, s);
    t = merge(l2, merge(r, r2));
}

void inorder(TreapNode *t, string& s) {
    if (t == nullptr) return;
    inorder(t->l, s);
    s.push_back(t->c);
    inorder(t->r, s);
}

TreapNode* build(const string& s) {
    TreapNode *t = nullptr;
    for (int c : s) {
        t = merge(t, new TreapNode(c));
    }
    return t;
}

void clean(TreapNode *t) {
    if (t == nullptr) return;
    clean(t->l);
    clean(t->r);
    delete t;
}

void test_build() {
    TreapNode *t = build("abcde");
    string s;
    inorder(t, s);
    assert(s == "abcde");
    clean(t);
}

void test_move_to_end() {
    TreapNode *t = build("abcde");
    move_range_to_end(t, 1, 3);
    move_range_to_end(t, 2, 3);
    move_range_to_end(t, 0, 2);
    
    
    string s;
    inorder(t, s);
    assert(s == "bcaed");

    clean(t);
}

int main() {
    //test_build();
    //test_move_to_end();

    int n, m;
    string s;
    cin >> n >> m;
    cin >> s;

    TreapNode *t = build(s);

    while (m--) {
        int a, b;
        cin >> a >> b;
        //cout << a << b << endl;
        move_range_to_end(t, a - 1, b - 1);
    }

    string out;
    inorder(t, out);
    cout << out << '\n';
    clean(t);
}