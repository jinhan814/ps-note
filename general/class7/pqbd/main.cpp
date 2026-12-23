#include <bits/stdc++.h>
using namespace std;

auto sol = [](string s) {
	auto f1 = [](char c) {
		if (string("ilmovwx").find(c) != -1) return c;
		if (c == 'p') return 'q';
		if (c == 'q') return 'p';
		if (c == 'b') return 'd';
		if (c == 'd') return 'b';
		return '#';
	};
	auto f2 = [](char c) {
		if (string("losxz").find(c) != -1) return c;
		if (c == 'p') return 'd';
		if (c == 'd') return 'p';
		if (c == 'q') return 'b';
		if (c == 'b') return 'q';
		if (c == 'u') return 'n';
		if (c == 'n') return 'u';
		return '#';
	};
	auto calc = [&](auto f) {
		int ret = 0;
		vector d(s.size(), -1);
		for (int i = 0, l = -1, r = -1; i < s.size(); i++) {
			if (i <= r) d[i] = min(d[l + r - i], r - i);
			int lim = min(i + 1, int(s.size()) - i);
			while (d[i] + 1 < lim && s[i - d[i] - 1] == f(s[i + d[i] + 1])) d[i]++;
			if (r < i + d[i]) l = i - d[i], r = i + d[i];
			ret = max(ret, 2 * d[i] + 1);
		}
		fill(d.begin(), d.end(), -1);
		for (int i = 0, l = -1, r = -1; i < s.size(); i++) {
			if (i <= r) d[i] = min(d[l + r - i + 1], r - i);
			int lim = min(i, int(s.size()) - i);
			while (d[i] + 1 < lim && s[i - d[i] - 2] == f(s[i + d[i] + 1])) d[i]++;
			if (r < i + d[i]) l = i - d[i] - 1, r = i + d[i];
			ret = max(ret, 2 * d[i] + 2);
		}
		return ret;
	};
	return max(calc(f1), calc(f2));
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	string s; cin >> s;
	int res = sol(s);
	if (res > 0) cout << res << '\n';
	else cout << "NOANSWER" << '\n';
}