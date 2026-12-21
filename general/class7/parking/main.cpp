#include <bits/stdc++.h>
using namespace std;

struct dinic {
	dinic(int n) : dep(n), idx(n), adj(n) {}
	void add_edge(int a, int b, int cap, int rcap = 0) {
		edge e{ b, (int)adj[b].size(), cap };
		edge r{ a, (int)adj[a].size(), rcap };
		adj[a].push_back(e);
		adj[b].push_back(r);
	}
	bool bfs(int s, int t) {
		fill(dep.begin(), dep.end(), 0);
		deque q{ s }; dep[s] = 1;
		while (q.size()) {
			int cur = q.front(); q.pop_front();
			for (auto [nxt, _, res] : adj[cur]) {
				if (res == 0 || dep[nxt]) continue;
				q.push_back(nxt);
				dep[nxt] = dep[cur] + 1;
			}
		}
		return dep[t] != 0;
	}
	int dfs(int cur, int t, int acc) {
		if (cur == t || acc == 0) return acc;
		for (int& i = idx[cur]; i < adj[cur].size(); i++) {
			auto& [nxt, inv, res] = adj[cur][i];
			if (res == 0 || dep[nxt] != dep[cur] + 1) continue;
			int val = dfs(nxt, t, min(acc, res));
			if (val == 0) continue;
			res -= val;
			adj[nxt][inv].res += val;
			return val;
		}
		return 0;
	}
	int flow(int s, int t) {
		int ret = 0;
		while (bfs(s, t)) {
			fill(idx.begin(), idx.end(), 0);
			while (1) {
				int f = dfs(s, t, 1 << 30);
				if (f == 0) break;
				ret += f;
			}
		}
		return ret;
	}
private:
	struct edge { int nxt, inv, res; };
	vector<int> dep, idx;
	vector<vector<edge>> adj;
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
		int p = buc[0].size() + buc[1].size();
		dinic g(p + 2);
		for (int i = 0; i < buc[0].size(); i++) {
			g.add_edge(p, i, 1);
		}
		for (int i = 0; i < buc[1].size(); i++) {
			g.add_edge(buc[0].size() + i, p + 1, 1);
		}
		for (int i = 0; i < buc[0].size(); i++) {
			for (int j = 0; j < buc[1].size(); j++) {
				if (c[i][j] > x) continue;
				g.add_edge(i, buc[0].size() + j, 1);
			}
		}
		return g.flow(p, p + 1) == buc[0].size();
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
