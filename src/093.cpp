#include<algorithm>
#include<cmath>
#include<iostream>
#include<set>
#include<string>
#include<vector>

bool apply_op(double a, double b, int op, double& out) {
  if (op == 0) {
    out = a + b;
    return true;
  } else if (op == 1) {
    out = a - b;
    return true;
  } else if (op == 2) {
    out = a * b;
    return true;
  } else if (op == 3) {
    if (std::fabs(b) < 1e-12)
      return false;
    out = a / b;
    return true;
  } else {
    return false;
  }
}

int main() {
  int best_len = 0;
  double r1, r2, r3, r4, x1, x2, x3, x4, tol = 1e-6;
  std::string best_digits;
  for (int a = 0; a <= 9; a++) {
    for (int b = a+1; b <= 9; b++) {
      for (int c = b+1; c <= 9; c++) {
        for (int d = c+1; d <= 9; d++) {
          std::vector<int> base = {a, b, c, d};
          std::set<int> results;
          std::sort(base.begin(), base.end());
          while(next_permutation(base.begin(), base.end())) {
            x1 = base[0], x2 = base[1], x3 = base[2], x4 = base[3];
            for (int op1 = 0; op1 < 4; op1++) {
              for (int op2 = 0; op2 < 4; op2++) {
                for (int op3 = 0; op3 < 4; op3++) {
                  if (
                    apply_op(x1, x2, op1, r1) && \
                    apply_op(r1, x3, op2, r2) && \
                    apply_op(r2, x4, op3, r3) && \
                    r3 > 0 && \
                    std::fabs(r3 - (r4 = std::round(r3))) < tol
                  ) {
                    results.insert(static_cast<int>(r4));
                  }
                  if (
                    apply_op(x2, x3, op2, r1) && \
                    apply_op(x1, r1, op1, r2) && \
                    apply_op(r2, x4, op3, r3) && \
                    r3 > 0 && \
                    std::fabs(r3 - (r4 = std::round(r3))) < tol
                  ) {
                    results.insert(static_cast<int>(r4));
                  }
                  if (
                    apply_op(x2, x3, op2, r1) && \
                    apply_op(r1, x4, op3, r2) && \
                    apply_op(x1, r2, op1, r3) && \
                    r3 > 0 && \
                    std::fabs(r3 - (r4 = std::round(r3))) < tol
                  ) {
                    results.insert(static_cast<int>(r4));
                  }
                  if (
                    apply_op(x3, x4, op3, r1) && \
                    apply_op(x2, r1, op2, r2) && \
                    apply_op(x1, r2, op1, r3) && \
                    r3 > 0 && \
                    std::fabs(r3 - (r4 = std::round(r3))) < tol
                  ) {
                    results.insert(static_cast<int>(r4));
                  }
                  if (
                    apply_op(x1, x2, op1, r1) && \
                    apply_op(x3, x4, op3, r2) && \
                    apply_op(r1, r2, op2, r3) && \
                    r3 > 0 && \
                    std::fabs(r3 - (r4 = std::round(r3))) < tol
                  ) {
                    results.insert(static_cast<int>(r4));
                  }
                }
              }
            }
          }
          int n = 1;
          while(results.count(n))
            n++;
          if (n - 1 > best_len) {
            best_len = n - 1;
            best_digits = std::to_string(a) + std::to_string(b) + (
              std::to_string(c) + std::to_string(d)
            );
          }
        }
      }
    }
  }
  std::cout << best_digits << std::endl;
  return 0;
}
