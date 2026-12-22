#include <bits/stdc++.h>
using namespace std;

auto bipartite_matching = [](auto adj) {
	int n = adj.size() - 1;
	vector par(n + 1, 0);
	vector c(n + 1, false);
	auto dfs = [&](const auto& self, int cur) {
		if (c[cur]) return false;
		c[cur] = true;
		for (int nxt : adj[cur]) {
			if (par[nxt] != 0 && !self(self, par[nxt])) continue;
			par[nxt] = cur;
			return true;
		}
		return false;
	};
	int res = 0;
	for (int i = 1; i <= n; i++) {
		fill(c.begin(), c.end(), false);
		if (dfs(dfs, i)) res++;
	}
	return res;
};

auto sol = [](int n, auto v) {
	auto f = [](int n) {
		for (int i = 2; i * i <= n; i++) if (n % i == 0) return 0;
		return 1;
	};
	sort(v.begin() + 1, v.end());
	vector ret(0, 0);
	for (int i = 1; i < n; i++) {
		if (f(v[0] + v[i]) == 0) continue;
		vector l(0, 0), r(0, 0);
		for (int j = 1; j < n; j++) {
			if (j == i) continue;
			if (v[j] & 1) l.push_back(v[j]);
			else r.push_back(v[j]);
		}
		vector adj(n - 1, vector(0, 0));
		for (int i = 0; i < l.size(); i++) {
			for (int j = 0; j < r.size(); j++) {
				if (f(l[i] + r[j]) == 0) continue;
				adj[i + 1].push_back(l.size() + 1 + j);
			}
		}
		if (bipartite_matching(adj) != n / 2 - 1) continue;
		ret.push_back(v[i]);
	}
	if (ret.empty()) ret.push_back(-1);
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n, 0);
	for (int i = 0; i < n; i++) cin >> v[i];
	auto res = sol(n, v);
	for (int x : res) cout << x << ' ';
	cout << '\n';
}