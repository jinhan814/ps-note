#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int m, auto v) {
	int ret = 0;
	vector c(n + 1, vector(n + 1, false));
	for (auto [a, b] : v) {
		if (a > b) swap(a, b);
		if (c[a][b]) continue;
		ret++;
		c[a][b] = true;
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector v(m, pair(0, 0));
	for (auto& [a, b] : v) cin >> a >> b;
	cout << sol(n, m, v) << '\n';
}
