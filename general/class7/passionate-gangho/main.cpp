#include <bits/stdc++.h>
using namespace std;

auto bipartite_matching(auto adj) {
	int n = adj.size() - 1;
	vector par(n + 1, 0), c(n + 1, 0);
	auto rec = [&](const auto& self, int cur) -> bool {
		if (c[cur]++) return 0;
		for (int nxt : adj[cur]){
			if (par[nxt] && !self(self, par[nxt])) continue;
			par[nxt] = cur;
			return 1;
		}
		return 0;
	};
	int res = 0;
	for (int i = 1; i <= n; i++) {
		fill(c.begin(), c.end(), 0);
		if (rec(rec, i)) res++;
	}
	return res;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector adj(n + m + 1, vector(0, 0));
	for (int i = 1; i <= n; i++) {
		int k; cin >> k;
		while (k--) {
			int x; cin >> x;
			adj[i].push_back(n + x);
		}
	}
	cout << bipartite_matching(adj) << '\n';
}
