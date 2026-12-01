#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, auto v) {
	vector ret(n, 1 << 30);
	for (int i = 0, j = 0; i < n; i = j) {
		while (j < n && v[i] == v[j]) j++;
		for (int k = i; k < j; k++) {
			if (i > 0) ret[k] = min(ret[k], k - i + 1);
			if (j < n) ret[k] = min(ret[k], j - k);
		}
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector v(n, 0);
	for (int i = 0; i < n; i++) cin >> v[i];
	auto res = sol(n, v);
	for (int i = 0; i < n; i++) cout << res[i] << ' ';
	cout << '\n';
}