#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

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

auto sol = [](string s) {
	auto sa = get_sa(s);
	auto lcp = get_lcp(s, sa);
	i64 ret = s.size();
	vector buc(1, -1);
	for (int i = 0; i < lcp.size(); i++) {
		while (buc.size() >= 2 && lcp[buc.back()] >= lcp[i]) {
			int v1 = lcp[buc.back()]; buc.pop_back();
			int v2 = i - buc.back();
			ret = max(ret, i64(v1) * v2);
		}
		buc.push_back(i);
	}
	while (buc.size() >= 2) {
		int v1 = lcp[buc.back()]; buc.pop_back();
		int v2 = lcp.size() - buc.back();
		ret = max(ret, i64(v1) * v2);
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	string s; cin >> s;
	cout << sol(s) << '\n';
}