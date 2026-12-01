#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int m, auto adj) {
	vector d(n + 1, vector(0, pair(0, 0)));
	deque q(1, pair(1, 0));
	d[1].push_back(pair(0, 0));
	while (q.size()) {
		auto [cur, i] = q.front();
		q.pop_front();
		if (cur == n) return d[cur][i].first;
		for (auto [nxt, x] : adj[cur]) {
			if (d[cur][i].second == x) continue;
			if (d[nxt].size() == 2) continue;
			if (d[nxt].size() && d[nxt][0].second == x) continue;
			d[nxt].push_back(pair(d[cur][i].first + 1, x));
			q.push_back(pair(nxt, d[nxt].size() - 1));
		}
	}
	return -1;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector adj(n + 1, vector(0, pair(0, 0)));
	for (int i = 0; i < m; i++) {
		int a, b, c; cin >> a >> b >> c;
		adj[a].push_back(pair(b, c));
	}
	cout << sol(n, m, adj) << '\n';
}