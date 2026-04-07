#include <bits/stdc++.h>
using namespace std;

namespace LIST {
    struct NODE {
        int val;
        NODE* next;
        NODE(int v=0): val(v), next(nullptr) {}
    };

    NODE *head = nullptr; // points to head node (first element) or nullptr when empty
    int len = 0;

    void init() {
        head = nullptr;
        len = 0;
    }

    // move to node at position i (0-based). assumes 0 <= i < len
    NODE* move(int i) {
        NODE* cur = head;
        while (i--) cur = cur->next;
        return cur;
    }

    void insert(int i, int x) {
        NODE* node = new NODE(x);
        if (len == 0) {
            // inserting into empty list; i must be 0
            head = node;
            node->next = node; // circular
        } else if (i == 0) {
            // insert before head, need to update tail->next
            NODE* tail = move(len-1);
            node->next = head;
            tail->next = node;
            head = node;
        } else {
            // insert before position i: find predecessor at i-1
            NODE* prev = move(i-1);
            node->next = prev->next;
            prev->next = node;
        }
        ++len;
    }

    void remove(int i) {
        if (len == 0) return; // safety
        if (len == 1) {
            // only one node; i must be 0
            delete head;
            head = nullptr;
            len = 0;
            return;
        }
        if (i == 0) {
            // remove head: need tail to fix circular link
            NODE* tail = move(len-1);
            NODE* old = head;
            head = head->next;
            tail->next = head;
            delete old;
        } else {
            NODE* prev = move(i-1);
            NODE* target = prev->next;
            prev->next = target->next;
            delete target;
        }
        --len;
    }

    void remove_insert(int i) {
        if (len <= 1) return;
        if (i == len - 1) return; // moving tail to tail: no change

        // compute current tail before any unlink so it's accurate
        NODE* tail = move(len - 1);

        if (i == 0) {
            // move head to tail
            NODE* old = head;
            head = head->next;
            tail->next = head; // close circle without old
            old->next = head;
            tail->next = old; // append old as new tail
        } else {
            // unlink target at position i and append after tail
            NODE* prev = move(i - 1);
            NODE* target = prev->next;
            prev->next = target->next;
            target->next = head;
            tail->next = target;
        }
        // length unchanged
    }

    void get_length() {
        cout << len << '\n';
    }

    void query(int i) {
        if (i < 0 || i >= len) {
            cout << -1 << '\n';
            return;
        }
        NODE* p = move(i);
        cout << p->val << '\n';
    }

    void get_max() {
        if (len == 0) {
            cout << -1 << '\n';
            return;
        }
        int m = INT_MIN;
        NODE* cur = head;
        for (int i = 0; i < len; ++i) {
            m = max(m, cur->val);
            cur = cur->next;
        }
        cout << m << '\n';
    }

    void clear() {
        if (len == 0) return;
        // break the circle to simplify deletion
        NODE* tail = move(len-1);
        tail->next = nullptr;
        NODE* cur = head;
        while (cur) {
            NODE* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
        head = nullptr;
        len = 0;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; if (!(cin >> n)) return 0;
    int op, x, p;
    LIST::init();
    for (int _ = 0; _ < n; ++_) {
        cin >> op;
        switch (op) {
            case 0:
                LIST::get_length();
                break;
            case 1:
                cin >> p >> x;
                LIST::insert(p, x);
                break;
            case 2:
                cin >> p;
                LIST::query(p);
                break;
            case 3:
                cin >> p;
                LIST::remove(p);
                break;
            case 4:
                cin >> p;
                LIST::remove_insert(p);
                break;
            case 5:
                LIST::get_max();
                break;
        }
    }
    LIST::clear();
    return 0;
}
