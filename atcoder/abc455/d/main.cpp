#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int q, auto qs) {
	vector par(n + 1, -1);
	for (auto [a, b] : qs) par[a] = b;
	vector adj(n + 1, vector(0, 0));
	for (int i = 1; i <= n; i++) {
		if (par[i] == -1) continue;
		adj[par[i]].push_back(i);
	}
	vector ret(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		if (par[i] != -1) continue;
		auto rec = [&](const auto& self, int cur) -> void {
			ret[i]++;
			for (int nxt : adj[cur]) self(self, nxt);
		};
		rec(rec, i);
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, q; cin >> n >> q;
	vector qs(q, array{ 0, 0 });
	for (int i = 0; i < q; i++) cin >> qs[i][0] >> qs[i][1];
	auto res = sol(n, q, qs);
	for (int i = 1; i <= n; i++) cout << res[i] << ' ';
	cout << '\n';
}