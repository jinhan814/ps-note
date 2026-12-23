#include <bits/stdc++.h>
using namespace std;

struct node {
	node() : l(-1), r(-1), mx(-1) {}
	node(int x) : l(x), r(x), mx(0) {}
	node operator+(const node& x) const {
		if (mx == -1) return x;
		if (x.mx == -1) return *this;
		node ret;
		ret.l = min(l, x.l);
		ret.r = max(r, x.r);
		ret.mx = max(mx, x.mx);
		if (l < x.r) ret.mx = max(ret.mx, x.r - l);
		return ret;
	}
	int get() const {
		return mx;
	}
private:
	int l, r, mx;
};

struct segtree {
	segtree(int n) : sz(1 << (__lg(n - 1 | 1) + 1)), tree(sz << 1) {}
	void update(int i, node x) {
		tree[--i |= sz] = x;
		while (i >>= 1) tree[i] = tree[i << 1] + tree[i << 1 | 1];
	}
	node query(int l, int r) const {
		node res_l, res_r;
		for (--l |= sz, --r |= sz; l <= r; l >>= 1, r >>= 1) {
			if (l & 1) res_l = res_l + tree[l++];
			if (~r & 1) res_r = tree[r--] + res_r;
		}
		return res_l + res_r;
	}
private:
	int sz;
	vector<node> tree;
};

auto sol = [](int n, int q, auto v, auto qs) {
	segtree tree(n);
	for (int i = 1; i <= n; i++) tree.update(i, v[i]);
	vector ret(0, 0);
	for (auto [op, a, b] : qs) {
		if (op == 1) tree.update(a, b);
		else ret.push_back(tree.query(a, b).get());
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n + 1, 0);
	for (int i = 1; i <= n; i++) cin >> v[i];
	int q; cin >> q;
	vector qs(q, array{ 0, 0, 0 });
	for (auto& [op, a, b] : qs) cin >> op >> a >> b;
	auto res = sol(n, q, v, qs);
	for (int x : res) cout << x << '\n';
}