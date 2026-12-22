#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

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
private:
	int sz;
	vector<int> tree;
};

auto sol = [](int n, int m, auto v) {
	vector buc1(m + 1, vector(0, 0));
	vector buc2(m + 1, vector(0, 0));
	for (auto [a, b] : v) {
		buc1[min(a + b, m)].push_back(a);
		if (a + b <= m) continue;
		buc2[a].push_back(a + b - m);
	}
	i64 ret = 0;
	fenwick tree(m);
	for (int i = m; i >= 1; i--) {
		for (int x : buc1[i]) tree.update(x, 1);
		for (int x : buc2[i]) ret += tree.query(x);
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector v(n, array{ 0, 0 });
	for (int i = 0; i < n; i++) cin >> v[i][0] >> v[i][1];
	cout << sol(n, m, v) << '\n';
}