#include <iostream>
#include <vector>

int main() {
  std::ios::sync_with_stdio(false);
  std::std::cin.tie(nullptr);

  int n;
  std::cin >> n;

  std::vector<long long> a;
  std::vector<long long> b;
  std::vector<long long> d;

  for (int i = 0; i < n; ++i) {
    long long ai;
    std::cin >> ai;
    a.push_back(ai);
  }
  for (int i = 0; i < n; ++i) {
    long long bi;
    std::cin >> bi;
    b.push_back(bi);
  }

  for (int i = 0; i < n; ++i) {
    d.push_back(a[i] - b[i]);
  }

  int q;
  std::cin >> q;

  for (int i = 0; i < q; i++) {
    long long x;
    std::cin >> x;

    long long target = -x;

    int l = 0;
    int r = n;
    while (l < r) {
      int mid = (r + l) / 2;
      if (d[mid] >= target) {
        r = mid;
      } else {
        l = mid + 1;
      }
    }
    int p = l;

    int i1 = std::max(0, p - 1);
    int i2 = std::min(n - 1, p);

    long long v1 = std::max(a[i1] + x, b[i1]);
    long long v2 = std::max(a[i2] + x, b[i2]);

    int ans;
    if (v2 <= v1) {
      ans = i2;
    } else {
      ans = i1;
    }

    std::cout << ans + 1 << '\n';

    q--;
  }
}