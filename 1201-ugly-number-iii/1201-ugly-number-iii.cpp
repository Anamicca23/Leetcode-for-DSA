class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(1LL * a, b), ac = lcm(1LL * a, c), bc = lcm(1LL * b, c), abc = lcm(ab, c);
        auto count = [&](long long x) {  // ugly numbers up to x
            return x / a + x / b + x / c - x / ab - x / bc - x / ac + x / abc;
        };

        long long x = (__int128)n * abc / count(abc);  // every abc numbers hold count(abc) ugly ones, evenly enough
        x = max({x / a * a, x / b * b, x / c * c});  // the last ugly number up to x
        long long have = count(x);
        while (have < n) {  // too few: step to the next ugly number
            x = min({x - x % a + a, x - x % b + b, x - x % c + c});
            have++;
        }
        while (have > n) {  // too many: step back to the previous one
            x--;
            x = max({x / a * a, x / b * b, x / c * c});
            have--;
        }
        return x;
    }
};