#include <bits/stdc++.h>
using namespace std;

struct fenwick {
	fenwick(int n) : sz(n), tree(n + 1) {}
	void update(int i, int x) {
		for (; i <= sz; i += i & -i) tree[i] += x;
	}
	int query(int i) const {
		int ret = 0;
		for (; i; i -= i & -i) ret += tree[i];
		return ret;
	}
	int query(int l, int r) const {
		return query(r) - query(l - 1);
	}
private:
	int sz;
	vector<int> tree;
};

auto sol = [](int n, int q, auto v, auto qs) {
	vector a(q, 0), b(n, 0);
	iota(a.begin(), a.end(), 0);
	iota(b.begin(), b.end(), 1);
	sort(a.begin(), a.end(), [&](int i, int j) {
		return qs[i][2] > qs[j][2];
	});
	sort(b.begin(), b.end(), [&](int i, int j) {
		return v[i] > v[j];
	});
	fenwick tree(n);
	vector ret(q, 0);
	for (int i = 0, j = 0; i < q; i++) {
		auto [l, r, k] = qs[a[i]];
		while (j < n && v[b[j]] > k) tree.update(b[j], 1), j++;
		ret[a[i]] = tree.query(l, r);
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
	for (auto& [l, r, k] : qs) cin >> l >> r >> k;
	auto res = sol(n, q, v, qs);
	for (int x : res) cout << x << '\n';
}