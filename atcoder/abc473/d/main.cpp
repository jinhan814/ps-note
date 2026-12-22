#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int k) {
	vector ret(k + 1, vector(0, vector(0, 0)));
	vector v(0, 0);
	auto rec = [&](const auto& self, int i, int val) {
		if (i == n + 1) {
			ret[val].push_back(v);
			return;
		}
		for (int x = 0; i * x <= val; x++) {
			v.push_back(x);
			self(self, i + 1, val - i * x);
			v.pop_back();
		}
	};
	rec(rec, 2, k);
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, k; cin >> n >> k;
	auto res = sol(n, k);
	for (int i = 0; i <= k; i++) {
		for (auto v : res[i]) {
			cout << i;
			for (int x : v) cout << ' ' << x;
			cout << '\n';
		}
	}
}