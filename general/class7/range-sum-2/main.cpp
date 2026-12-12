#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

struct segtree {
	segtree(int n) : sz(1 << (__lg(n - 1 | 1) + 1)), tree(sz << 1), lazy(sz << 1) {}
	void update(int l, int r, i64 x) {
		auto rec = [&](const auto& self, int node, int node_l, int node_r) {
			push(node, node_l, node_r);
			if (node_r < l || r < node_l) return;
			if (l <= node_l && node_r <= r) {
				lazy[node] = x;
				push(node, node_l, node_r);
				return;
			}
			int mid = (node_l + node_r) >> 1;
			self(self, node << 1, node_l, mid);
			self(self, node << 1 | 1, mid + 1, node_r);
			tree[node] = tree[node << 1] + tree[node << 1 | 1];
		};
		rec(rec, 1, 1, sz);
	}
	i64 query(int l, int r) {
		auto rec = [&](const auto& self, int node, int node_l, int node_r) {
			push(node, node_l, node_r);
			if (node_r < l || r < node_l) return i64(0);
			if (l <= node_l && node_r <= r) return tree[node];
			int mid = (node_l + node_r) >> 1;
			i64 r1 = self(self, node << 1, node_l, mid);
			i64 r2 = self(self, node << 1 | 1, mid + 1, node_r);
			return r1 + r2;
		};
		return rec(rec, 1, 1, sz);
	}
private:
	int sz;
	vector<i64> tree;
	vector<i64> lazy;
	void push(int i, int l, int r) {
		if (i < sz) {
			lazy[i << 1] += lazy[i];
			lazy[i << 1 | 1] += lazy[i];
		}
		tree[i] += (r - l + 1) * lazy[i];
		lazy[i] = 0;
	}
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m, k; cin >> n >> m >> k;
	segtree tree(n);
	for (int i = 1; i <= n; i++) {
		i64 x; cin >> x;
		tree.update(i, i, x);
	}
	for (int i = 0; i < m + k; i++) {
		int op; cin >> op;
		if (op == 1) {
			int l, r; cin >> l >> r;
			i64 x; cin >> x;
			tree.update(l, r, x);
		}
		else {
			int l, r; cin >> l >> r;
			cout << tree.query(l, r) << '\n';
		}
	}
}
