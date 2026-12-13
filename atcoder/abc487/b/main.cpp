#include <bits/stdc++.h>
using namespace std;

auto sol = [](int a, int b) {
	for (int i = 1; i <= 20; i++) {
		int v1 = (2 * a - b) << i;
		int v2 = 2 * a;
		if (v1 >= v2) return i;
	}
	return -1;
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int a, b; cin >> a >> b;
	cout << sol(a, b) << '\n';
}
