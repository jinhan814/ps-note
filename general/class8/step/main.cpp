#include <bits/stdc++.h>
using namespace std;

struct node {
	node() : sz(0), sl(0), sr(0), mx(0), l(false), r(false) {}
	node(bool x) : sz(1), sl(1), sr(1), mx(1), l(x), r(x) {}
	node operator+(const node& x) const {
		if (sz == 0) return x;
		if (x.sz == 0) return *this;
		node ret;
		ret.sz = sz + x.sz;
		ret.sl = sl;
		ret.sr = x.sr;
		ret.mx = max(mx, x.mx);
		ret.l = l;
		ret.r = x.r;
		if (r == x.l) {
			if (sl == sz) ret.sl = sz + x.sl;
			if (x.sr == x.sz) ret.sr = sr + x.sz;
			ret.mx = max(ret.mx, sr + x.sl);
		}
		return ret;
	}
	int get() const {
		return mx;
	}
private:
	int sz, sl, sr, mx;
	bool l, r;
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

auto sol = [](int n, int q, auto qs) {
	segtree tree(n);
	vector c(n + 1, false);
	for (int i = 1; i <= n; i++) {
		c[i] = i % 2 == 0;
		tree.update(i, node(c[i]));
	}
	vector ret(q, 0);
	for (int i = 0; i < q; i++) {
		int p = qs[i];
		c[p] = !c[p];
		tree.update(p, node(c[p]));
		ret[i] = tree.query(1, n).get();
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, q; cin >> n >> q;
	vector qs(q, 0);
	for (int i = 0; i < q; i++) cin >> qs[i];
	auto res = sol(n, q, qs);
	for (int i = 0; i < q; i++) cout << res[i] << '\n';
}