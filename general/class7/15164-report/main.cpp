#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

auto sol = [](string s) {
	i64 ret = 0;
	vector d(s.size(), -1);
	for (int i = 0, l = -1, r = -1; i < s.size(); i++) {
		if (i <= r) d[i] = min(d[l + r - i], r - i);
		int lim = min(i + 1, int(s.size()) - i);
		while (d[i] + 1 < lim && s[i - d[i] - 1] == s[i + d[i] + 1]) d[i]++;
		if (r < i + d[i]) l = i - d[i], r = i + d[i];
		ret += d[i] + 1;
	}
	for (int i = 0, l = -1, r = -1; i < s.size(); i++) {
		d[i] = -1;
		if (i <= r) d[i] = min(d[l + r - i + 1], r - i);
		int lim = min(i, int(s.size()) - i);
		while (d[i] + 1 < lim && s[i - d[i] - 2] == s[i + d[i] + 1]) d[i]++;
		if (r < i + d[i]) l = i - d[i] - 1, r = i + d[i];
		ret += d[i] + 1;
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	string s; cin >> s;
	cout << sol(s) << '\n';
}