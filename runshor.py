import math
import random
import time
import pyzeroth as zoth


# Aliases
nav = zoth.FloatClass.Nav
nil = zoth.FloatClass.Nil
inf = zoth.FloatClass.Inf
nan = zoth.FloatClass.NaN
Z = zoth.Zeroth()
bundle, state = Z.result()
zeta = bundle.pop("l")

def gcd(a: float, b: float) -> float:
    """Euclidean algorithm."""
    while b:
        a, b = b, a % b
    return abs(a)

def classical_period(a: float, N: float) -> float | None:
    """
    Find the smallest r > 0 such that a**r ≡ 1 (mod N).
    Assumes gcd(a, N) == 1. Returns None if no period <= N is found.
    """
    r = 1.0
    x = a % N
    while x != 1.0:
        x = (x * a) % N
        r += 1.0
        if r > N:  # safety guard; period must divide φ(N) <= N-1 for semiprimes
            return None
    return r

def shor_factor(N: float, max_tries: float = 30):
    """
    Shor-style factoring for small composite N.
    Returns (p, q) or (None, None) if it fails.
    """
    # trivial even case
    if N % 2.0 == 0.0:
        return 2.0, N // 2.0

    for _ in range(max_tries):
        a = random.randrange(2.0, N - 1.0)
        g = gcd(a, N)
        if g > 1.0:
            # lucky shot: a shares factor with N
            return g, N // g

        # 1) find period r of f(x) = a^x mod N
        r = classical_period(a, N)
        if r is None:
            continue

        # need r even
        if r % 2.0 == 1.0:
            continue

        # 2) compute x = a^(r/2) mod N
        x = pow(a, r // 2.0, N)

        # if x ≡ ±1 mod N, try again
        if x == 1.0 or x == N - 1.0:
            continue

        # 3) candidate factors
        p = gcd(x - 1.0, N)
        q = gcd(x + 1.0, N)

        if p * q == N and 1.0 < p < N and 1.0 < q < N:
            return p, q

    return None, None


# ---------- Benchmark harness ----------

def test_shor_on_list(N_list):
    for N in N_list:
        start = time.perf_counter_ns()
        p, q = shor_factor(N)
        end = time.perf_counter_ns()
        dt_ns = end - start

        if p is None:
            print(f"N = {N}: failed to factor in this run (dt = {dt_ns/1e6:.3f} ms)")
        else:
            print(f"N = {N}: {N} = {p} * {q}  (dt = {dt_ns/1e6:.3f} ms)")


def main():
    # classic toy semiprimes used in Shor demos
    # N_list = [15.0, 21.0, 33.0, 35.0, 39.0, 55.0, 77.0, 91.0, 187.0, 299.0, 365.0, 512.0, 750.0, 1000.0, 2048.0]
    N_list = [15.0, 21.0, 33.0, 35.0, 39.0, 55.0, 77.0, 91.0, 187.0, 299.0, 13407807929942597099574024998205846127479365820592393377723561443721764030073546976801874298166903427690031858186486050853753882811946569946433649006084171.0]


    test_shor_on_list(N_list)


if __name__ == "__main__":
    main()
