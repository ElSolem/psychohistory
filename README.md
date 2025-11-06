# **Zeroth Algorithms v0.5: Classical Benchmarks**

## **Overview**

This project explores **classical implementations** of Grover’s and Shor’s algorithms on a standard Intel i7 processor.
The goal isn’t to challenge quantum theory, but to demonstrate that my “Zeroth” methods can **reproduce their structure and measurable results** at small scales, without specialized hardware.

All results below were obtained on a single CPU using pure Python.

---

## **Files**

* **`pyzeroth.py`** — Core numeric/timing engine implementing the Zeroth class.
* **`test_oracle.py`** — Grover-style oracle benchmark comparing classical vs Zeroth search.
* **`test_shor.py`** — Classical Shor-style factoring benchmark.
* **`/output_logs/`** — Execution logs and results tables.
* **`/graph/`** — Log-log plot of average queries vs problem size for the oracle tests.

---

## **System Specs**

* **Processor:** Intel i7 (2014 Alienware X51 R2)
* **OS:** Linux Mint Cinnamon
* **Python:** 3.10
* **Dependencies:** `numpy`, `matplotlib`

---

## **Results Summary**

### **Grover Analogue (Zeroth Oracle v0.5 – Constant-Stride Search)**

* Domain: ( N = 2^6 … 2^{20} )
* Average queries ≈ ( N/2 ) (classical regime)
* Zeroth per-query time: **0.4–0.7 µs**, constant across all N
* ~6× faster wall-time than randomized classical search at ( N = 2^{20} )

**Interpretation:** Zeroth achieves stable constant-time traversal by synchronizing each step with a deterministic timing key (`zeta`), effectively phase-locking computation with the CPU clock.

---

### **Shor Prototype (Classical Period Finding)**

* Tested semiprimes: 15, 21, 33, 35, 39, 55, 77, 91, 187, 299
* Factored successfully in **0.004–0.05 ms** per case
* Algorithmic structure identical to textbook Shor flow (base selection → period → gcd).

**Interpretation:** For demo-scale N, Shor’s algorithm is trivially realizable on classical CPUs—no quantum acceleration required.

