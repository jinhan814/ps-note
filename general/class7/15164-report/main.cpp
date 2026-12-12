#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

auto manacher = [](string s) {
	vector d(s.size(), 0);
	for (int i = 0, l = -1, r = -1; i < s.size(); i++) {
		if (i < r) d[i] = min(r - i, d[l + r - i]);
		while (0 <= i - d[i] && i + d[i] < s.size()) {
			if (s[i - d[i]] != s[i + d[i]]) break;
			d[i]++;
		}
		if (i + d[i] > r) l = i - d[i], r = i + d[i];
	}
	return d;
};

auto sol = [](string s) {
	string t = "$";
	for (char c : s) {
		t.push_back(c);
		t.push_back('$');
	}
	i64 ret = 0;
	auto d = manacher(t);
	for (int i = 1; i < d.size() - 1; i++) {
		if (i & 1) ret += d[i] / 2;
		else ret += (d[i] - 1) / 2;
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	string s; cin >> s;
	cout << sol(s) << '\n';
}
