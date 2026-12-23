#!/usr/bin/env python3
"""Floating-point crosscheck of results/cert_O2.txt with mpmath. Not part of the proof.

For each of the twenty cases the matching function at E = -1 is evaluated at the two ends of the
certified interval for a_c, and must change sign there. The exterior solution uses mpmath's own
Bessel function K with imaginary order; the interior solution is a power series in mpmath
arithmetic. The node conditions, which select the root, are not rechecked here.
"""
import re
import sys
from pathlib import Path

from mpmath import mp, mpf, mpc, besselk, sqrt

mp.dps = 80
CERT = Path(__file__).resolve().parent.parent / "results" / "cert_O2.txt"
ALPHA_INV = mpf("137.035999084")
LAMBDA_C = mpf("386.15926796")  # fm


def interior(a, radius, ball):
    """(u, v) at r = radius for the solution regular at the origin, V = v0 + v2 r^2."""
    v0 = -3 * a / (2 * radius) if ball else -a / radius
    v2 = a / (2 * radius**3) if ball else mpf(0)
    U, W = [mpf(0), mpf(1)], [mpf(0), None]
    W[1] = (2 + v0) * U[0]  # W_0 = 0, U_1 = 1
    u, v, power, small, n = mpf(0), mpf(0), mpf(1), 0, 0
    while small < 8:
        if n >= len(U):
            U.append(-(v0 * W[n - 1] + (v2 * W[n - 3] if n >= 3 else 0)) / (n - 1))
            W.append(None)
        if n >= 1:
            W[n] = ((2 + v0) * U[n - 1] + (v2 * U[n - 3] if n >= 3 else 0)) / (n + 1)
        du, dv = U[n] * power, W[n] * power
        u, v = u + du, v + dv
        small = small + 1 if n > 4 and abs(du) + abs(dv) < mpf(10) ** (-mp.dps + 5) else 0
        power *= radius
        n += 1
        if n > 2000:
            raise ArithmeticError("series did not converge")
    return u, v


def matching(a, radius, ball):
    u, v = interior(a, radius, ball)
    nu = sqrt(a * a - 1)
    mu = mpc(0, 2 * nu)
    x = sqrt(8 * a * radius)
    k = besselk(mu, x).real
    dk = (-(besselk(mu - 1, x) + besselk(mu + 1, x)) / 2).real
    a_v_ext = x / 2 * dk - k
    return a * v * k - u * a_v_ext


def main():
    head = re.compile(r"^R_rms = ([0-9.]+) fm, (shell|ball),")
    line = re.compile(r"^\s*(a_c|Z_crit)\s+in \[([0-9.]+), ([0-9.]+)\]")
    case, bad, seen = None, 0, 0
    print("crosscheck_mpmath: matching function at the ends of each certified a_c interval (80 digits)")
    for text in CERT.read_text().splitlines():
        m = head.match(text)
        if m:
            case = (m.group(1), m.group(2))
            continue
        m = line.match(text)
        if not m or case is None:
            continue
        lo, hi = mpf(m.group(2)), mpf(m.group(3))
        if m.group(1) == "a_c":
            a_lo, a_hi = lo, hi
            continue
        r = mpf(case[0]) / LAMBDA_C
        radius = r * sqrt(mpf(5) / 3) if case[1] == "ball" else r
        f_lo = matching(a_lo, radius, case[1] == "ball")
        f_hi = matching(a_hi, radius, case[1] == "ball")
        sign_change = f_lo * f_hi < 0
        z_ok = lo <= a_hi * ALPHA_INV and hi >= a_lo * ALPHA_INV
        ok = sign_change and z_ok
        bad += not ok
        seen += 1
        print("R_rms = %s fm, %s: sign change %s, Z_crit = a_c/alpha %s"
              % (case[0], case[1], "yes" if sign_change else "NO", "consistent" if z_ok else "NOT consistent"))
        case = None
    good = bad == 0 and seen == 20
    print("%d cases checked, %d failed" % (seen, bad))
    print("ALL CROSSCHECKS PASSED" if good else "CROSSCHECK FAILED")
    return 0 if good else 1


if __name__ == "__main__":
    sys.exit(main())
