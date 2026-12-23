#include <bits/stdc++.h>
using namespace std;

auto get_sa = [](string s) {
	int n = s.size();
	int m = max(256, n) + 1;
	vector sa(n, 0), r(n << 1, 0), nr(n << 1, 0);
	vector idx(n, 0), cnt(m, 0);
	for (int i = 0; i < n; i++) sa[i] = i, r[i] = s[i];
	for (int d = 1; d < n; d <<= 1) {
		auto cmp = [&](int a, int b) {
			if (r[a] < r[b]) return true;
			if (r[a] == r[b] && r[a + d] < r[b + d]) return true;
			return false;
		};
		for (int i = 0; i < m; i++) cnt[i] = 0;
		for (int i = 0; i < n; i++) cnt[r[i + d]]++;
		for (int i = 1; i < m; i++) cnt[i] += cnt[i - 1];
		for (int i = n - 1; i >= 0; i--) idx[--cnt[r[i + d]]] = i;
		for (int i = 0; i < m; i++) cnt[i] = 0;
		for (int i = 0; i < n; i++) cnt[r[i]]++;
		for (int i = 1; i < m; i++) cnt[i] += cnt[i - 1];
		for (int i = n - 1; i >= 0; i--) sa[--cnt[r[idx[i]]]] = idx[i];
		nr[sa[0]] = 1;
		for (int i = 1; i < n; i++) nr[sa[i]] = nr[sa[i - 1]] + cmp(sa[i - 1], sa[i]);
		for (int i = 0; i < n; i++) r[i] = nr[i];
		if (r[sa[n - 1]] == n) break;
	}
	return sa;
};

auto get_lcp = [](string s, auto sa) {
	int n = s.size();
	vector lcp(n - 1, 0), isa(n, 0);
	for (int i = 0; i < n; i++) isa[sa[i]] = i;
	for (int i = 0, k = 0; i < n; i++) if (isa[i]) {
		for (int j = sa[isa[i] - 1]; s[i + k] == s[j + k]; k++);
		lcp[isa[i] - 1] = k ? k-- : 0;
	}
	return lcp;
};

auto sol = [](string a, string b) {
	if (a.size() > b.size()) return 0;
	vector cnt(26, 0);
	int acc = 26;
	auto update = [&](char c, int x) {
		c -= 'a';
		if (cnt[c] == 0) acc--;
		cnt[c] += x;
		if (cnt[c] == 0) acc++;
	};
	vector c(b.size(), false);
	for (int i = 0; i < a.size(); i++) {
		update(a[i], 1);
		update(b[i], -1);
	}
	for (int i = a.size(); i <= b.size(); i++) {
		if (acc == 26) c[i - a.size()] = true;
		update(b[i - a.size()], 1);
		if (i < b.size()) update(b[i], -1);
	}
	auto sa = get_sa(b);
	auto lcp = get_lcp(b, sa);
	int ret = 0;
	for (int i = 0, p = -1; i < b.size(); i++) {
		if (!c[sa[i]]) continue;
		bool flag = true;
		if (p != -1) {
			int mn = 1 << 30;
			for (int j = p; j < i; j++) mn = min(mn, lcp[j]);
			if (mn >= a.size()) flag = false;
		}
		if (flag) ret++;
		p = i;
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	string a, b; cin >> a >> b;
	cout << sol(a, b) << '\n';
}