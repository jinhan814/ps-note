#include <bits/stdc++.h>
using namespace std;

struct union_find {
	union_find(int n) : p(n, -1) {}
	int find(int x) {
		return p[x] < 0 ? x : p[x] = find(p[x]);
	}
	int cnt(int x) {
		return -p[find(x)];
	}
	bool merge(int a, int b) {
		a = find(a);
		b = find(b);
		if (a == b) return false;
		p[a] += p[b];
		p[b] = a;
		return true;
	}
private:
	vector<int> p;
};

auto sol = [](int n, int q, auto p, auto qs) {
	vector c(n + 1, q);
	for (int i = 0; i < q; i++) {
		if (qs[i][0] != 0) continue;
		c[qs[i][1]] = i;
	}
	union_find uf(n + 1);
	vector buc(q, vector(0, 0));
	for (int i = 2; i <= n; i++) {
		if (c[i] == q) uf.merge(i, p[i]);
		else buc[c[i]].push_back(i);
	}
	vector ret(0, false);
	for (int iter = q - 1; iter >= 0; iter--) {
		for (int i : buc[iter]) uf.merge(i, p[i]);
		if (qs[iter][0] != 1) continue;
		ret.push_back(uf.find(qs[iter][1]) == uf.find(qs[iter][2]));
	}
	reverse(ret.begin(), ret.end());
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, q; cin >> n >> q;
	vector p(n + 1, 0);
	vector qs(n + q - 1, array{ 0, 0, 0 });
	for (int i = 2; i <= n; i++) cin >> p[i];
	for (auto& [op, a, b] : qs) {
		cin >> op >> a;
		if (op == 1) cin >> b;
	}
	auto res = sol(n, n + q - 1, p, qs);
	for (bool x : res) cout << (x ? "YES" : "NO") << '\n';
}
