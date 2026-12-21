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

auto sol = [](int n, i64 m, auto v) {
	auto calc = [&](int x) {
		vector p(n + 1, i64(0));
		for (int i = 1; i <= n; i++) {
			p[i] = p[i - 1] + v[i - 1] - x;
		}
		auto c = p;
		sort(c.begin(), c.end());
		c.erase(unique(c.begin(), c.end()), c.end());
		i64 ret = 0;
		fenwick tree(c.size());
		for (int i = n; i >= 0; i--) {
			p[i] = lower_bound(c.begin(), c.end(), p[i]) - c.begin() + 1;
			ret += tree.query(p[i] - 1);
			tree.update(p[i], 1);
		}
		return ret;
	};
	int lo = 1, hi = 1'000'000'001;
	while (lo + 1 < hi) {
		int mid = (lo + hi) / 2;
		if (calc(mid) < m) lo = mid;
		else hi = mid;
	}
	return lo;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	i64 m; cin >> m;
	vector v(n, 0);
	for (int i = 0; i < n; i++) cin >> v[i];
	cout << sol(n, m, v) << '\n';
}
