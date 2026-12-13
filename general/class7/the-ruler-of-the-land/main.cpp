#include <bits/stdc++.h>
using namespace std;

auto bipartite_matching(auto adj) {
	int n = adj.size() - 1;
	vector par(n + 1, 0), c(n + 1, 0);
	auto rec = [&](const auto& self, int cur) {
		if (c[cur]++) return false;
		for (int nxt : adj[cur]) {
			if (par[nxt] && !self(self, par[nxt])) continue;
			par[nxt] = cur;
			return true;
		}
		return false;
	};
	int ret = 0;
	for (int i = 1; i <= n; i++) {
		fill(c.begin(), c.end(), 0);
		if (rec(rec, i)) ret++;
	}
	return ret;
};

auto sol = [](int n, int m, auto v) {
	vector adj(n + m + 1, vector(0, 0));
	for (int i = 1; i <= n; i++) {
		for (int j : v[i]) adj[i].push_back(n + j);
	}
	return bipartite_matching(adj);
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector v(n + 1, vector(0, 0));
	for (int i = 1; i <= n; i++) {
		int k; cin >> k;
		v[i].resize(k);
		for (int& x : v[i]) cin >> x;
	}
	cout << sol(n, m, v) << '\n';
}