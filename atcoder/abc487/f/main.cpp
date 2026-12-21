#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

auto sol = [](int n, int m, auto v, auto adj) {
	vector dp(n + 1, array{ i64(1) << 60, i64(1) << 60 });
	auto rec = [&](const auto& self, int cur) -> void {
		i64 acc = 0;
		for (int nxt : adj[cur]) {
			adj[nxt].erase(find(adj[nxt].begin(), adj[nxt].end(), cur));
			self(self, nxt);
			acc += dp[nxt][0];
		}
		sort(adj[cur].begin(), adj[cur].end(), [&](int i, int j) {
			return dp[i][1] - dp[i][0] < dp[j][1] - dp[j][0];
		});
		vector psum(adj[cur].size() + 1, i64(0));
		for (int i = 0; i < adj[cur].size(); i++) {
			int nxt = adj[cur][i];
			psum[i + 1] = psum[i] + dp[nxt][1] - dp[nxt][0];
		}
		for (int i = 0; i <= (adj[cur].size() + m - 1) / m; i++) {
			i64 val = i64(i) * v[cur] + acc;
			if (i * m < adj[cur].size()) val += psum[adj[cur].size() - i * m];
			dp[cur][0] = min(dp[cur][0], val);
		}
		for (int i = 1; i <= (adj[cur].size() + m) / m; i++) {
			i64 val = i64(i) * v[cur] + acc;
			if (i * m - 1 < adj[cur].size()) val += psum[adj[cur].size() - (i * m - 1)];
			dp[cur][1] = min(dp[cur][1], val);
		}
	};
	rec(rec, 1);
	return dp[1][0];
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector v(n + 1, 0);
	vector adj(n + 1, vector(0, 0));
	for (int i = 1; i < n; i++) {
		int a, b; cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	for (int i = 1; i <= n; i++) cin >> v[i];
	cout << sol(n, m, v, adj) << '\n';
}
