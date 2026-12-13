#include <bits/stdc++.h>
using namespace std;

struct segtree {
	segtree(int n) : sz(1 << (__lg(n - 1 | 1) + 1)), tree(sz << 1), lazy(sz << 1) {}
	void update(int l, int r) {
		auto rec = [&](const auto& self, int node, int node_l, int node_r) -> void {
			push(node, node_l, node_r);
			if (node_r < l || r < node_l) return;
			if (l <= node_l && node_r <= r) {
				lazy[node] = true;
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
	int query(int l, int r) {
		auto rec = [&](const auto& self, int node, int node_l, int node_r) -> int {
			push(node, node_l, node_r);
			if (node_r < l || r < node_l) return 0;
			if (l <= node_l && node_r <= r) return tree[node];
			int mid = (node_l + node_r) >> 1;
			int r1 = self(self, node << 1, node_l, mid);
			int r2 = self(self, node << 1 | 1, mid + 1, node_r);
			return r1 + r2;
		};
		return rec(rec, 1, 1, sz);
	}
private:
	int sz;
	vector<int> tree;
	vector<bool> lazy;
	void push(int i, int l, int r) {
		if (!lazy[i]) return;
		if (i < sz) {
			lazy[i << 1] = !lazy[i << 1];
			lazy[i << 1 | 1] = !lazy[i << 1 | 1];
		}
		tree[i] = r - l + 1 - tree[i];
		lazy[i] = false;
	}
};

auto sol = [](int n, int q, auto qs) {
	vector ret(0, 0);
	segtree tree(n);
	for (auto [op, a, b] : qs) {
		if (op == 0) tree.update(a, b);
		else ret.push_back(tree.query(a, b));
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, q; cin >> n >> q;
	vector qs(q, array{ 0, 0, 0 });
	for (auto& [op, a, b] : qs) cin >> op >> a >> b;
	auto res = sol(n, q, qs);
	for (int x : res) cout << x << '\n';
}
