#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

auto sol = [](int n, string s) {
	vector p(n + 1, array{ 0, 0, 0 });
	for (int i = 0; i < n; i++) {
		p[i + 1] = p[i];
		p[i + 1][s[i] - 'A']++;
	}
	auto f = [&](int i, int j) {
		if (p[j][0] - p[i][0] == 0) return false;
		if (p[j][1] - p[i][1] == 0) return false;
		if (p[j][2] - p[i][2] == 0) return false;
		return true;
	};
	if (!f(0, n)) return i64(0);
	int l = 1, r = n;
	while (!f(0, l)) l++;
	while (!f(r - 1, n)) r--;
	i64 ret = 0;
	for (int i = l, j = l; i <= r - 4; i++) {
		if (j < i) j = i;
		while (j <= r && !f(i, j)) j++;
		if (j > r) break;
		ret += r - j;
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	string s; cin >> s;
	cout << sol(n, s) << '\n';
}