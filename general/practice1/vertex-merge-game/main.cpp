#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

struct union_find {
	union_find(int n) : p(n, -1) {}
	int find(int x) {
		return p[x] < 0 ? x : p[x] = find(p[x]);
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

auto sol = [](int n, int m, auto e) {
	sort(e.begin(), e.end(), greater{});
	union_find uf(n + 1);
	i64 v1 = i64(n) * (n + 2) * (2 * n - 1) / 24;
	i64 v2 = 0;
	for (auto [c, a, b] : e) if (uf.merge(a, b)) v2 += c;
	if (v1 == v2) return string("tie");
	if (v1 > v2) return string("win");
	return string("lose");
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m; cin >> n >> m;
	vector e(m, array{ 0, 0, 0 });
	for (auto& [c, a, b] : e) cin >> a >> b >> c;
	cout << sol(n, m, e) << '\n';
}