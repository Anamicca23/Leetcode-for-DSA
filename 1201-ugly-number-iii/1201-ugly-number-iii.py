class Solution:
    def nthUglyNumber(self, n: int, a: int, b: int, c: int) -> int:
        ab, ac, bc, abc = lcm(a, b), lcm(a, c), lcm(b, c), lcm(a, b, c)

        def count(x) -> int:  # ugly numbers up to x
            return x // a + x // b + x // c - x // ab - x // bc - x // ac + x // abc

        x = n * abc // count(abc)  # every abc numbers hold count(abc) ugly ones, evenly enough
        x = max(x // a * a, x // b * b, x // c * c)  # the last ugly number up to x
        have = count(x)
        while have < n:  # too few: step to the next ugly number
            x = min(x - x % a + a, x - x % b + b, x - x % c + c)
            have += 1
        while have > n:  # too many: step back to the previous one
            x -= 1
            x = max(x // a * a, x // b * b, x // c * c)
            have -= 1
        return x