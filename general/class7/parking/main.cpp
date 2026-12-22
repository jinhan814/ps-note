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

auto sol = [](int n, int m, auto v) {
	vector buc(2, vector(0, pair(0, 0)));
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (v[i][j] == 'C') buc[0].push_back(pair(i, j));
			if (v[i][j] == 'P') buc[1].push_back(pair(i, j));
		}
	}
	vector c(buc[0].size(), vector(buc[1].size(), 1 << 30));
	for (int iter = 0; iter < buc[0].size(); iter++) {
		auto [x1, y1] = buc[0][iter];
		vector d(n, vector(m, -1)); d[x1][y1] = 0;
		vector q(1, pair(x1, y1));
		while (q.size()) {
			vector nq(0, pair(0, 0));
			for (auto [x, y] : q) {
				for (int i = 0; i < 4; i++) {
					int nx = x + "1012"[i] - '1';
					int ny = y + "2101"[i] - '1';
					if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
					if (v[nx][ny] == 'X') continue;
					if (d[nx][ny] != -1) continue;
					d[nx][ny] = d[x][y] + 1;
					nq.push_back(pair(nx, ny));
				}
			}
			q.swap(nq);
		}
		for (int i = 0; i < buc[1].size(); i++) {
			auto [x2, y2] = buc[1][i];
			if (d[x2][y2] == -1) continue;
			c[iter][i] = d[x2][y2];
		}
	}
	auto check = [&](int x) {
		vector adj(buc[0].size() + buc[1].size() + 1, vector(0, 0));
		for (int i = 1; i <= buc[0].size(); i++) {
			for (int j = 1; j <= buc[1].size(); j++) {
				if (c[i - 1][j - 1] > x) continue;
				adj[i].push_back(buc[0].size() + j);
			}
		}
		return bipartite_matching(adj) == buc[0].size();
	};
	int lo = -1, hi = 1 << 30;
	while (lo + 1 < hi) {
		int mid = (lo + hi) / 2;
		if (!check(mid)) lo = mid;
		else hi = mid;
	}
	if (hi == 1 << 30) hi = -1;
	return hi;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector v(n, string{});
	for (int i = 0; i < n; i++) cin >> v[i];
	cout << sol(n, m, v) << '\n';
}
