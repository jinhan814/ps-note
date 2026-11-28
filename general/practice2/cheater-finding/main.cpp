#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n) {
	vector ret(0, vector(0, pair(0, 0)));
	for (int i = 1; i <= n - 1; i++) {
		for (int j = n; j >= 0; j--) {
			if (j == 0 && n % 2 == 1) continue;
			vector buc(0, pair(0, 0));
			auto f = [&](int a, int b) {
				if (i % 2 == 0) b = n - b + 1;
				buc.push_back(pair(a, b));
			};
			if ((n - j) % 2 == 0) {
				for (int p = 2; p <= j; p++) f(i, p);
				for (int p = max(j, 1); p <= n; p++) f(i + 1, p);
			}
			else {
				for (int p = n - 1; p >= j; p--) f(i + 1, p);
				for (int p = j; p >= 1; p--) f(i, p);
			}
			ret.push_back(buc);
		}
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	auto res = sol(n);
	cout << res.size() << '\n';
	cout << 1 << ' ' << 1 << '\n';
	for (auto buc : res) {
		cout << buc.size();
		for (auto [a, b] : buc) cout << ' ' << a << ' ' << b;
		cout << '\n';
	}
}