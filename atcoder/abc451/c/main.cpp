#include <bits/stdc++.h>
using namespace std;

auto sol = [](int q, auto qs) {
	vector ret(0, 0);
	priority_queue<int, vector<int>, greater<>> pq;
	for (auto [op, x] : qs) {
		if (op == 1) pq.push(x), x = -1;
		while (pq.size() && pq.top() <= x) pq.pop();
		ret.push_back(pq.size());
	}
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int q; cin >> q;
	vector qs(q, array{ 0, 0 });
	for (auto& [op, x] : qs) cin >> op >> x;
	auto res = sol(q, qs);
	for (int x : res) cout << x << '\n';
}