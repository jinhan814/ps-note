#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int q, auto v, auto qs) {
	vector c(101, false);
	for (int x : v) c[x] = true;
	for (auto [a, b] : qs) {
		c[a] = false;
		c[b] = true;
	}
	vector ret(0, 0);
	for (int i = 1; i <= 100; i++) {
		if (!c[i]) continue;
		ret.push_back(i);
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, q; cin >> n >> q;
	vector v(n, 0);
	vector qs(q, array{ 0, 0 });
	for (int i = 0; i < n; i++) cin >> v[i];
	for (int i = 0; i < q; i++) cin >> qs[i][0] >> qs[i][1];
	auto res = sol(n, q, v, qs);
	for (int i = 0; i < n; i++) cout << res[i] << ' ';
	cout << '\n';
}
