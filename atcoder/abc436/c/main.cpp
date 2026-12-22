#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int m, auto v) {
	set s{ pair(0, 0) };
	s.clear();
	for (auto [a, b] : v) {
		bool flag = true;
		for (int dx = -1; dx <= 1; dx++) {
			for (int dy = -1; dy <= 1; dy++) {
				if (!s.count(pair(a + dx, b + dy))) continue;
				flag = false;
				break;
			}
			if (!flag) break;
		}
		if (flag) s.insert(pair(a, b));
	}
	return int(s.size());
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector v(m, array{ 0, 0 });
	for (int i = 0; i < m; i++) cin >> v[i][0] >> v[i][1];
	cout << sol(n, m, v) << '\n';
}