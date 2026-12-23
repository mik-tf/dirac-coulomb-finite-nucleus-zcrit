"""Floating-point search over mixtures of two shells (not certified).

For each root-mean-square radius R (in reduced Compton wavelengths) it compares
the critical coupling a_c = Z alpha of the mixture
(1-p) delta_{s1} + p delta_{s2} with that of the single shell of radius R.
Mixtures with s2 > 30 are dropped. Needs numpy. Run:

    python3 code/two_shells.py > results/two_shells.txt
"""
import numpy as np

tq = np.linspace(0, 9, 3001)
ch = np.cosh(tq)
wq = np.ones_like(tq)
wq[0] = .5


def theta_ext(r, a):
    """Angle of the exterior decaying solution, valid where x >= 2 nu."""
    x = np.sqrt(8 * a * r)
    nu = np.sqrt(a * a - 1)
    e = np.exp(-x[:, None] * (ch - 1)) * np.cos(2 * nu[:, None] * tq) * wq
    K = e.sum(1)
    Kp = -(e * ch).sum(1)
    return np.arctan((x / 2 * Kp / K - 1) / a)


def regular_angle(a, phi, br, rs, n):
    """RK4 in ln r for the regular solution, through the break points br."""
    r0 = br[0]
    th = np.arctan((2 - a * phi(r0 * 0 + 1e-300)) * r0 / 3)

    def f(r, th):
        return -np.sin(2 * th) + 2 * r * np.cos(th) ** 2 - a * r * phi(r)

    pts = list(br) + [rs]
    for p, q in zip(pts[:-1], pts[1:]):
        h = np.log(q / p) / n
        g = np.exp(h / 2)
        r = p.copy()
        for _ in range(n):
            rm = r * g
            rn = rm * g
            k1 = f(r, th)
            k2 = f(rm, th + h / 2 * k1)
            k3 = f(rm, th + h / 2 * k2)
            k4 = f(rn, th + h * k3)
            th = th + h / 6 * (k1 + 2 * k2 + 2 * k3 + k4)
            r = rn
    return th


def solve(phi, br, T, n, hi, lo=1.0001, it=32):
    """Bisection for the critical coupling of each potential a * phi."""
    m = len(T)
    lo = np.full(m, lo)
    hi = np.full(m, float(hi))
    for _ in range(it):
        a = (lo + hi) / 2
        nu = np.sqrt(a * a - 1)
        rs = np.maximum(T * 1.0001, (2 * nu + 1.5) ** 2 / (8 * a))
        neg = regular_angle(a, phi, br, rs, n) < theta_ext(rs, a)
        hi = np.where(neg, a, hi)
        lo = np.where(neg, lo, a)
    return (lo + hi) / 2


total = positives = 0
for R in [0.001, 0.02, 0.1, 0.3, 1, 3, 10]:
    A = np.concatenate([[.999, .99, .95], np.linspace(.9, .05, 9), [.01]])
    B = np.concatenate([[1.001, 1.01, 1.05], [1.1, 1.25, 1.5, 2, 3, 5, 10, 30]])
    x, y = [z.ravel() for z in np.meshgrid(A, B)]
    # first entry: the single shell, used as the reference
    y = np.concatenate([[1.0], y])
    x = np.concatenate([[.5], x])
    p = (1 - x * x) / (y * y - x * x)
    p[0] = 1
    s1 = R * x
    s2 = R * y
    keep = s2 <= 30
    s1, s2, p = s1[keep], s2[keep], p[keep]
    a = solve(lambda r: (1 - p) / np.maximum(r, s1) + p / np.maximum(r, s2),
              [s1 * 1e-3, s1, s2], s2, n=400 if R < 1 else 1500, hi=2 * R + 7)
    d = a[1:] - a[0]
    i = d.argmax()
    total += len(d)
    positives += int((d > 0).sum())
    print("R=%g shell a=%.6f  max(mix-shell)=%.3e at s1/R=%.3f s2/R=%.3f p=%.4f; "
          "min diff %.3f; positives %d/%d"
          % (R, a[0], d[i], s1[i + 1] / R, s2[i + 1] / R, p[i + 1], d.min(),
             (d > 0).sum(), len(d)), flush=True)
print("total mixtures %d, above the shell %d" % (total, positives))
