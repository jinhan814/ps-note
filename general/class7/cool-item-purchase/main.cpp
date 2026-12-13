#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int a, int b) {
	if (a < b) swap(a, b);
	int ret = (n + a - 1) / a * a;
	for (int i = 0; i <= min(n / a, b); i++) {
		int cnt = (max(n - a * i, 0) + b - 1) / b;
		ret = min(ret, a * i + b * cnt);
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, a, b; cin >> n >> a >> b;
	cout << sol(n, a, b) << '\n';
}