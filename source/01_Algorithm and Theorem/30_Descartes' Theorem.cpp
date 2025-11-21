#include <bits/stdc++.h>
using namespace std;

// Function to find the fourth circle's
// when three radius are given
double findRadius(double r1, double r2, double r3) {
  double r4 = (r1 * r2 * r3)
              / (r1 * r2 + r2 * r3
                 + r1 * r3 + 2.0 * sqrt(r1 * r2 * r3 * (r1 + r2 + r3)));
  return r4;
}

// Driver code
int main() {
  // Radius of three circles
  double r1 = 1;
  double r2 = 1;
  double r3 = 1;
  // Calculation of r4 using formula given above
  double r4 = findRadius(r1, r2, r3);
  cout << "The radius of fourth circle: " << r4;
  return 0;
}