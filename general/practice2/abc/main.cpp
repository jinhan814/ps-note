#include <bits/stdc++.h>
using namespace std;

auto sol = [](string s) {
	int n = s.size();
	vector dp(n, vector(n, 0));
	for (int sz = 1; sz <= n; sz++) {
		for (int i = 0; i <= n - sz; i++) {
			int j = i + sz - 1;
			dp[i][j] = sz;
			for (int p = i; p <= j - 1; p++) {
				dp[i][j] = min(dp[i][j], dp[i][p] + dp[p + 1][j]);
			}
			if (s[i] != 'A' || s[j] != 'C') continue;
			for (int p = i + 1; p <= j - 1; p++) {
				if (s[p] != 'B') continue;
				int val = 1;
				if (i + 1 <= p - 1) val += dp[i + 1][p - 1];
				if (p + 1 <= j) val += dp[p + 1][j - 1];
				dp[i][j] = min(dp[i][j], val);
			}
		}
	}
	return dp[0][n - 1];
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	string s; cin >> s;
	cout << sol(s) << '\n';
}