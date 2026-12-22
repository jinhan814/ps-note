#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, auto v, int q, auto qs) {
	vector c(100'001, 0);
	for (int x : v) c[x]++;
	for (int i = 1; i <= 100'000; i++) {
		for (int j = 2; i * j <= 100'000; j++) {
			c[i * j] += c[i];
		}
	}
	vector ret(q, 0);
	for (int i = 0; i < q; i++) ret[i] = c[qs[i]];
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n, 0);
	for (int i = 0; i < n; i++) cin >> v[i];
	int q; cin >> q;
	vector qs(q, 0);
	for (int i = 0; i < q; i++) cin >> qs[i];
	auto res = sol(n, v, q, qs);
	for (int x : res) cout << x << ' ';
	cout << '\n';
}