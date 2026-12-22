#include <bits/stdc++.h>
using namespace std;

auto sol = [](int x, int q, auto qs) {
	priority_queue<int> pq1;
	priority_queue<int, vector<int>, greater<>> pq2;
	auto push = [&](int x) {
		if (pq1.size() == pq2.size()) pq1.push(x);
		else pq2.push(x);
		while (pq1.size() && pq2.size() && pq1.top() > pq2.top()) {
			int v1 = pq1.top();
			int v2 = pq2.top();
			pq1.pop();
			pq2.pop();
			pq1.push(v2);
			pq2.push(v1);
		}
	};
	push(x);
	vector ret(0, 0);
	for (auto [a, b] : qs) {
		push(a);
		push(b);
		ret.push_back(pq1.top());
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int x, q; cin >> x >> q;
	vector qs(q, pair(0, 0));
	for (auto& [a, b] : qs) cin >> a >> b;
	auto res = sol(x, q, qs);
	for (int x : res) cout << x << '\n';
}