#include <bits/stdc++.h>
using namespace std;

auto sol = [](int n, int m, string s) {
	int ret = 0;
	for (int i = 0; i < m; i++) {
		if (i == n) break;
		for (int l = i, r = i; l < n; l = r) {
			while (r < n && s[l] == s[r]) r += m;
			if (s[l] == 'o') ret++;
		}
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	string s; cin >> s;
	cout << sol(n, m, s) << '\n';
}
