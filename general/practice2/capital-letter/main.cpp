#include <bits/stdc++.h>
using namespace std;

constexpr int mod = 1'000'000'007;

constexpr int add(int a, int b) {
	return a + b < mod ? a + b : a + b - mod;
}

constexpr int sub(int a, int b) {
	return a < b ? a - b + mod : a - b;
}

auto sol = [](string s) {
	vector dp(s.size() + 1, 0); dp[0] = 1;
	vector buc(26, vector(0, 0));
	for (int i = 1; i <= s.size(); i++) {
		int x = s[i - 1] - 'a';
		dp[i] = dp[i - 1];
		buc[x].push_back(i);
		if (buc[x].size() < 3) continue;
		dp[i] = add(dp[i], dp[buc[x][buc[x].size() - 3] - 1]);
		if (buc[x].size() < 4) continue;
		dp[i] = sub(dp[i], dp[buc[x][buc[x].size() - 4] - 1]);
	}
	return sub(dp[s.size()], 1);
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	string s; cin >> s;
	cout << sol(s) << '\n';
}