#include <iostream>
#include <vector>

void Add(int val, int pos, int& best, int& best_pos, int& second,
         int& second_pos) {
  if (pos == -1 || pos == best_pos || pos == second_pos) {
    return;
  }

  if (best_pos == -1 || val < best) {
    second = best;
    second_pos = best_pos;
    best = val;
    best_pos = pos;
  } else if (second_pos == -1 || val < second) {
    second = val;
    second_pos = pos;
  }
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  std::cin >> n >> q;

  std::vector<int> a(n);

  for (int i = 0; i < n; i++) {
    std::cin >> a[i];
  }

  std::vector<int> logs(n + 1, 0);

  for (int i = 2; i <= n; i++) {
    logs[i] = logs[i / 2] + 1;
  }

  int k = logs[n] + 1;

  std::vector<std::vector<int>> val1(k, std::vector<int>(n, 0));
  std::vector<std::vector<int>> pos1(k, std::vector<int>(n, -1));
  std::vector<std::vector<int>> val2(k, std::vector<int>(n, 0));
  std::vector<std::vector<int>> pos2(k, std::vector<int>(n, -1));

  for (int i = 0; i < n; i++) {
    val1[0][i] = a[i];
    pos1[0][i] = i;
  }

  for (int j = 1; j < k; j++) {
    int len = 1 << j;
    int mid = len / 2;

    for (int i = 0; i + len <= n; i++) {
      int best = 0;
      int best_pos = -1;
      int second = 0;
      int second_pos = -1;

      Add(val1[j - 1][i], pos1[j - 1][i], best, best_pos, second, second_pos);
      Add(val2[j - 1][i], pos2[j - 1][i], best, best_pos, second, second_pos);
      Add(val1[j - 1][i + mid], pos1[j - 1][i + mid], best, best_pos, second,
          second_pos);
      Add(val2[j - 1][i + mid], pos2[j - 1][i + mid], best, best_pos, second,
          second_pos);

      val1[j][i] = best;
      pos1[j][i] = best_pos;
      val2[j][i] = second;
      pos2[j][i] = second_pos;
    }
  }

  for (int i = 0; i < q; i++) {
    int l;
    int r;
    std::cin >> l >> r;

    l--;
    r--;

    int len = r - l + 1;
    int j = logs[len];
    int l2 = r - (1 << j) + 1;

    int best = 0;
    int best_pos = -1;
    int second = 0;
    int second_pos = -1;

    Add(val1[j][l], pos1[j][l], best, best_pos, second, second_pos);
    Add(val2[j][l], pos2[j][l], best, best_pos, second, second_pos);
    Add(val1[j][l2], pos1[j][l2], best, best_pos, second, second_pos);
    Add(val2[j][l2], pos2[j][l2], best, best_pos, second, second_pos);

    std::cout << second << '\n';
  }
}