#include "shoes.h"
#include <bits/stdc++.h>
using namespace std;

using i64 = long long;

struct fenwick {
	fenwick(int n) : sz(n), tree(n + 1) {}
	void update(int i, int x) {
		for (; i <= sz; i += i & -i) tree[i] += x;
	}
	int query(int i) const {
		int ret = 0;
		for (; i; i -= i & -i) ret += tree[i];
		return ret;
	}
private:
	int sz;
	vector<int> tree;
};

i64 count_swaps(vector<int> v) {
	int n = v.size() / 2;
	vector c(2 * n + 1, 0);
	vector p(0, 0);
	vector buc(2 * n + 1, vector(0, 0));
	for (int i = 0; i < 2 * n; i++) {
		if (c[n - v[i]] > 0) c[n - v[i]]--;
		else p.push_back(abs(v[i])), c[n + v[i]]++;
		buc[n + v[i]].push_back(i);
	}
	i64 ret = 0;
	fenwick tree(2 * n);
	for (int i = n - 1; i >= 0; i--) {
		int v1 = buc[n + p[i]].back();
		int v2 = buc[n - p[i]].back();
		buc[n + p[i]].pop_back();
		buc[n - p[i]].pop_back();
		ret += tree.query(v1);
		tree.update(v1 + 1, 1);
		ret += tree.query(v2);
		tree.update(v2 + 1, 1);
	}
	return ret;
}