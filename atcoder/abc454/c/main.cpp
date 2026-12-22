#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int m, auto adj) {
	vector c(n + 1, false); c[1] = true;
	vector q(1, 1);
	while (q.size()) {
		int x = q.back(); q.pop_back();
		for (int i : adj[x]) {
			if (c[i]) continue;
			c[i] = true;
			q.push_back(i);
		}
	}
	int ret = 0;
	for (int i = 1; i <= n; i++) {
		if (!c[i]) continue;
		ret++;
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector adj(n + 1, vector(0, 0));
	for (int i = 0; i < m; i++) {
		int a, b; cin >> a >> b;
		adj[a].push_back(b);
	}
	cout << sol(n, m, adj) << '\n';
}