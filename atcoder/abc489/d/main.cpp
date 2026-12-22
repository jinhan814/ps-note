#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, auto v) {
	vector adj(n + 1, vector(0, 0));
	for (int i = 1; i <= n; i++) {
		adj[v[i]].push_back(i);
	}
	int ret = 0;
	vector c(n + 1, false);
	for (int i = 1; i <= n; i++) {
		if (c[i]) continue;
		int a = i, b = i;
		do a = v[a], b = v[v[b]]; while (a != b);
		do a = v[a], ret++; while (a != b);
		vector q(1, a);
		c[a] = true;
		while (q.size()) {
			int cur = q.back(); q.pop_back();
			for (int nxt : adj[cur]) {
				if (c[nxt]) continue;
				c[nxt] = true;
				q.push_back(nxt);
			}
		}
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n + 1, 0);
	for (int i = 1; i <= n; i++) cin >> v[i];
	cout << sol(n, v) << '\n';
}
