#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int m, auto v) {
	for (int i = 0; i < n; i++) {
		if (v[i][0] != 'x') continue;
		if (v[i][1] != 'x') continue;
		return i + 1;
	}
	for (int i = 0; i < m; i++) {
		if (v[0][i] != 'x') continue;
		return -(i + 1);
	}
	assert(0);
	return -1;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector v(n, string{});
	for (int i = 0; i < n; i++) cin >> v[i];
	int res = sol(n, m, v);
	if (res > 0) cout << "Faucet " << res << '\n';
	else cout << "Drain " << -res << '\n';
}