#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

auto sol = [](int n, auto v) {
	vector adj(n + 1, vector(0, 0));
	for (int i = 1; i <= n; i++) {
		adj[v[i]].push_back(i);
	}
	i64 ret = 0;
	vector c(n + 1, -1);
	for (int i = 1; i <= n; i++) {
		if (c[i] != -1) continue;
		int a = i, b = i;
		do a = v[a], b = v[v[b]]; while (a != b);
		int cnt = 0;
		do a = v[a], cnt++; while (a != b);
		vector acc(cnt, 0);
		auto rec = [&](const auto& self, int cur, int val) -> void {
			ret += acc[val];
			c[cur] = val;
			acc[val]++;
			val = val + 1 < cnt ? val + 1 : 0;
			for (int nxt : adj[cur]) {
				if (c[nxt] != -1) continue;
				self(self, nxt, val);
			}
		};
		rec(rec, a, 0);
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
