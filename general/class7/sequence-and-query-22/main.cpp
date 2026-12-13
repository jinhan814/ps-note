#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

struct segtree {
	segtree(int n) : sz(1 << (__lg(n - 1 | 1) + 1)), tree(sz << 1) {}
	void update(int i, i64 x) {
		tree[--i |= sz] = x;
		while (i >>= 1) tree[i] = tree[i << 1] + tree[i << 1 | 1];
	}
	i64 query(int l, int r) const {
		i64 ret = 0;
		for (--l |= sz, --r |= sz; l <= r; l >>= 1, r >>= 1) {
			if (l & 1) ret += tree[l++];
			if (~r & 1) ret += tree[r--];
		}
		return ret;
	}
private:
	int sz;
	vector<i64> tree;
};

auto sol = [](int n, int q, auto v, auto qs) {
	vector c(0, pair(0, 0));
	for (int i = 0, j = 0; i < q; i++) {
		if (qs[i][0] != 1) continue;
		c.push_back(pair(qs[i][1], qs[i][2]));
	}
	vector buc(c.size() + 1, vector(0, 0));
	for (int i = 0, j = 0; i < q; i++) {
		if (qs[i][0] != 2) continue;
		buc[qs[i][1]].push_back(i);
	}
	segtree tree(n);
	for (int i = 1; i <= n; i++) {
		tree.update(i, v[i]);
	}
	vector res(q, i64(0));
	for (int i = 0; i <= c.size(); i++) {
		for (int p : buc[i]) res[p] = tree.query(qs[p][2], qs[p][3]);
		if (i == c.size()) continue;
		tree.update(c[i].first, c[i].second);
	}
	vector ret(0, i64(0));
	for (int i = 0; i < q; i++) {
		if (qs[i][0] != 2) continue;
		ret.push_back(res[i]);
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n + 1, 0);
	for (int i = 1; i <= n; i++) cin >> v[i];
	int q; cin >> q;
	vector qs(q, array{ 0, 0, 0, 0 });
	for (auto& [op, a, b, c] : qs) {
		cin >> op >> a >> b;
		if (op == 2) cin >> c;
	}
	auto res = sol(n, q, v, qs);
	for (i64 x : res) cout << x << '\n';
}