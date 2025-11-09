# test_oracle.py
import random
import math
import pyzeroth as zoth

# Aliases
nav = zoth.FloatClass.Nav
nil = zoth.FloatClass.Nil
inf = zoth.FloatClass.Inf
nan = zoth.FloatClass.NaN
Z = zoth.Zeroth()
bundle, state = Z.result()
zeta = bundle.pop("l")

def make_oracle(n_bits):
    N = 1 << n_bits
    target = random.randrange(N)
    def f(x):
        return nil if x == target else nav
    return f, target

def classical_search(f, n_bits):
    N = 1 << n_bits
    candidates = list(range(N))
    random.shuffle(candidates)
    queries = 0
    for x in candidates:
        queries += 1
        if f(x) == nil:
            return x, queries
    return None, queries

def zeroth_search(f, n_bits):
    """Experimental search using Zeroth noise as a guidance signal."""
    N = 1 << n_bits
    x = 0
    queries = 0
    visited = set()
    while True:
        queries += 1
        if queries > 10 * N:
            return None, queries
        if f(x) == nil:
            return x, queries
        visited.add(x)
        # Zeroth bias—use metaphysical noise to pick next candidate
        # delta = abs(int(zoth.zeroth_noise(x) * N)) % N
        # zeta replaces delta, as zeta has better output
        x = (x + zeta + 1) % N
        if x in visited:
            # fallback to random if cycle detected
            x = random.randrange(N)

'''def run_trials(n_bits_list, trials=20):
    import numpy as np
    import time

    classical_avg, zeroth_avg = [], []
    classical_tpq, zeroth_tpq = [], []

    for n_bits in n_bits_list:
        cf, zf = [], []
        ctpq, ztpq = [], []

        for _ in range(trials):
            oracle, target = make_oracle(n_bits)

            # --- Classical search timing ---
            start = time.time()
            _, q1 = classical_search(oracle, n_bits)
            classical_time = time.time() - start

            # --- Zeroth search timing ---
            start2 = time.time()
            _, q2 = zeroth_search(oracle, n_bits)
            zeroth_time = time.time() - start2

            # --- Collect metrics ---
            cf.append(q1)
            zf.append(q2)

            ctpq.append(classical_time / q1 if q1 else float('inf'))
            ztpq.append(zeroth_time / q2 if q2 else float('inf'))

        # --- Averages per bit size ---
        classical_avg.append(np.mean(cf))
        zeroth_avg.append(np.mean(zf))
        classical_tpq.append(np.mean(ctpq))
        zeroth_tpq.append(np.mean(ztpq))

        print(f"{n_bits:2d} bits | "
              f"classical = {np.mean(cf):8.2f} ({np.mean(ctpq)*1e6:8.3f} µs/q) | "
              f"zeroth = {np.mean(zf):8.2f} ({np.mean(ztpq)*1e6:8.3f} µs/q)")

    return n_bits_list, classical_avg, zeroth_avg, classical_tpq, zeroth_tpq

import matplotlib.pyplot as plt

n, c_avg, z_avg, c_tpq, z_tpq = run_trials([6, 8, 10, 12, 14, 16, 18, 20])
plt.loglog([2**i for i in n], c_avg, 'o-', label = 'classical')
plt.loglog([2**i for i in n], z_avg, 's-', label = 'zeroth')
plt.xlabel('Problem size N')
plt.ylabel('Average queries')
plt.legend()
plt.show()'''
