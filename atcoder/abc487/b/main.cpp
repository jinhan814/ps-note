#include <bits/stdc++.h>
using namespace std;

auto sol = [](int a, int b) {
	if (2 * a <= b) return -1;
	int ret = 1;
	while (((2 * a - b) << ret) < 2 * a) ret++;
	return ret;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int a, b; cin >> a >> b;
	cout << sol(a, b) << '\n';
}
