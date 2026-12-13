#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int m, auto v1, auto v2) {
	if (n > m) return vector(0, pair(0, 0));
	sort(v1.begin(), v1.end());
	sort(v2.begin(), v2.end());
	int dx1 = v2[0][0] - v1[0][0];
	int dy1 = v2[0][1] - v1[0][1];
	int dx2 = v2[m - 1][0] - v1[n - 1][0];
	int dy2 = v2[m - 1][1] - v1[n - 1][1];
	vector c(0, array{ 0, 0 });
	for (auto [a, b] : v1) c.push_back(array{ a + dx1, b + dy1 });
	for (auto [a, b] : v1) c.push_back(array{ a + dx2, b + dy2 });
	sort(c.begin(), c.end());
	c.erase(unique(c.begin(), c.end()), c.end());
	if (c != v2) return vector(0, pair(0, 0));
	vector ret(1, pair(dx1, dy1));
	if (dx1 != dx2 || dy1 != dy2) ret.push_back(pair(dx2, dy2));
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector v1(n, array{ 0, 0 });
	vector v2(m, array{ 0, 0 });
	for (auto& [a, b] : v1) cin >> a >> b;
	for (auto& [a, b] : v2) cin >> a >> b;
	auto res = sol(n, m, v1, v2);
	if (res.size()) {
		cout << res.size() << '\n';
		for (auto [a, b] : res) cout << a << ' ' << b << '\n';
	}
	else {
		cout << -1 << '\n';
	}
}
