#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

struct node {
	node() : sz(), acc(), mn(), mn_l(), mn_r(), mx(), mx_l(), mx_r() {}
	node(i64 x) : sz(1), acc(x), mn(x), mn_l(x), mn_r(x), mx(x), mx_l(x), mx_r(x) {}
	node operator+ (const node& x) const {
		if (sz == 0) return x;
		if (x.sz == 0) return *this;
		node ret;
		ret.sz = sz + x.sz;
		ret.mn = min({ mn, x.mn, mn_r + x.mn_l });
		ret.mn_l = min(mn_l, acc + x.mn_l);
		ret.mn_r = min(x.mn_r, mn_r + x.acc);;
		ret.mx = max({ mx, x.mx, mx_r + x.mx_l });
		ret.mx_l = max(mx_l, acc + x.mx_l);
		ret.mx_r = max(x.mx_r, mx_r + x.acc);;
		ret.acc = acc + x.acc;
		return ret;
	}
	i64 get() const {
		if (mx <= 0) return mx;
		return max(mx, acc - mn);
	}
private:
	int sz;
	i64 acc;
	i64 mn, mn_l, mn_r;
	i64 mx, mx_l, mx_r;
};

struct segtree {
	segtree(int n) : sz(1 << (__lg(n - 1 | 1) + 1)), tree(sz << 1) {}
	void update(int i, node x) {
		tree[--i |= sz] = x;
		while (i >>= 1) tree[i] = tree[i << 1] + tree[i << 1 | 1];
	}
	i64 query(int l, int r) const {
		node res_l, res_r;
		for (--l |= sz, --r |= sz; l <= r; l >>= 1, r >>= 1) {
			if (l & 1) res_l = res_l + tree[l++];
			if (~r & 1) res_r = tree[r--] + res_r;
		}
		return (res_l + res_r).get();
	}
private:
	int sz;
	vector<node> tree;
};

auto sol = [](int n, int q, auto qs) {
	segtree tree(n);
	for (int i = 1; i <= n; i++) tree.update(i, 0);
	vector ret(0, i64(0));
	vector v(n + 1, i64(0));
	for (auto [op, a, b] : qs) {
		if (op == 1) v[a] += b, tree.update(a, v[a]);
		else ret.push_back(tree.query(1, n));
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, q; cin >> n >> q;
	vector qs(q, array{ 0, 0, 0 });
	for (auto& [op, a, b] : qs) {
		cin >> op;
		if (op == 1) cin >> a >> b;
	}
	auto res = sol(n, q, qs);
	for (i64 x : res) cout << x << '\n';
}