/* cert_wp18_dirac.c: rigorous enclosures of the critical charge Z_crit(R) of the
 * 1s_{1/2} (kappa = -1) Dirac level at E = -m c^2 for a thin shell and a uniform ball.
 *
 * No floating point is used anywhere: every real number is an interval [lo, hi] of
 * 512-bit two's complement fixed-point numbers with 256 fraction bits, lo rounded by
 * floor and hi by ceiling in every operation. No <math.h>, no libm. Every truncated
 * series carries an explicit remainder. Overflow or an undecided sign aborts.
 *
 * What is certified for each radius (units hbar = m = c = 1, a = Z alpha):
 *   the angle th_reg of the regular solution and the angle th_D of the decaying exterior
 *   solution satisfy th_reg > th_D at a = a_lo and th_reg < th_D at a = a_hi at the
 *   matching radius, on the correct branch (both angles in (-pi/2, pi/2): node checks).
 *   By the separatrix lemma of the paper, a_lo < a_c < a_hi.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define NL 16                 /* limbs */
#define FL 8                  /* fraction limbs: 256 bits */
typedef struct { uint32_t d[NL]; } fx;      /* two's complement, little endian */
typedef struct { fx lo, hi; } iv;
typedef struct { iv re, im; } cv;

static void die(const char *m) { printf("ABORT: %s\n", m); fflush(stdout); exit(2); }

/* ---------- fixed-point layer ---------- */
static const fx FX0;
static int neg(const fx *a) { return (int)(a->d[NL-1] >> 31); }
static int iszero(const fx *a) { for (int i = 0; i < NL; i++) if (a->d[i]) return 0; return 1; }
static fx fneg(fx a) {
    uint64_t c = 1;
    for (int i = 0; i < NL; i++) { c += (uint32_t)~a.d[i]; a.d[i] = (uint32_t)c; c >>= 32; }
    return a;
}
static void guard(const fx *a) {            /* keep |a| < 2^254 */
    uint32_t t = a->d[NL-1] >> 30;
    if (t == 1 || t == 2) die("overflow");
}
static fx fadd(fx a, fx b) {
    uint64_t c = 0;
    for (int i = 0; i < NL; i++) { c += (uint64_t)a.d[i] + b.d[i]; a.d[i] = (uint32_t)c; c >>= 32; }
    guard(&a); return a;
}
static fx fsub(fx a, fx b) { return fadd(a, fneg(b)); }
static int fcmp(fx a, fx b) { fx c = fsub(a, b); return neg(&c) ? -1 : !iszero(&c); }
static fx fint(int64_t n) {
    fx a = FX0; uint64_t m = n < 0 ? (uint64_t)(-n) : (uint64_t)n;
    a.d[FL] = (uint32_t)m; a.d[FL+1] = (uint32_t)(m >> 32);
    return n < 0 ? fneg(a) : a;
}
static fx ulp(void) { fx a = FX0; a.d[0] = 1; return a; }
static fx fpow2(int e) {                    /* 2^e, -256 <= e < 200 */
    fx a = FX0; int k = 32*FL + e; if (k < 0 || e > 200) die("fpow2");
    a.d[k/32] = 1u << (k%32); return a;
}
/* apply sign and directed rounding to a truncated magnitude */
static fx finish(fx q, int s, int inexact, int up) {
    if (neg(&q)) die("overflow");
    if (s) q = fneg(q);
    if (inexact && up && !s) q = fadd(q, ulp());
    if (inexact && !up && s) q = fsub(q, ulp());
    guard(&q); return q;
}
static fx fmul(fx a, fx b, int up) {
    int s = neg(&a) ^ neg(&b); if (neg(&a)) a = fneg(a); if (neg(&b)) b = fneg(b);
    uint32_t p[2*NL]; memset(p, 0, sizeof p);
    for (int i = 0; i < NL; i++) if (a.d[i]) {
        uint64_t c = 0;
        for (int j = 0; j < NL; j++) {
            c += (uint64_t)a.d[i]*b.d[j] + p[i+j]; p[i+j] = (uint32_t)c; c >>= 32;
        }
        p[i+NL] = (uint32_t)c;
    }
    int inex = 0; fx q;
    for (int i = 0; i < FL; i++) if (p[i]) inex = 1;
    for (int i = 0; i < NL; i++) q.d[i] = p[i+FL];
    for (int i = NL+FL; i < 2*NL; i++) if (p[i]) die("overflow in mul");
    return finish(q, s, inex, up);
}
/* floor(|a| 2^256 / |b|): short division when |b| is an integer below 2^32, else bit by bit */
static fx fdiv(fx a, fx b, int up) {
    if (iszero(&b)) die("division by zero");
    int s = neg(&a) ^ neg(&b); if (neg(&a)) a = fneg(a); if (neg(&b)) b = fneg(b);
    fx q = FX0; int single = 1;
    for (int i = 0; i < NL; i++) if (i != FL && b.d[i]) single = 0;
    if (single) {
        uint64_t rem = 0;
        for (int i = NL-1; i >= 0; i--) {
            rem = (rem << 32) | a.d[i]; q.d[i] = (uint32_t)(rem / b.d[FL]); rem %= b.d[FL];
        }
        return finish(q, s, rem != 0, up);
    }
    uint32_t r[NL+1]; memset(r, 0, sizeof r);
    for (int k = 32*(NL+FL)-1; k >= 0; k--) {
        uint32_t bit = k >= 32*FL ? (a.d[(k-32*FL)/32] >> (k%32)) & 1u : 0u;
        for (int i = NL; i > 0; i--) r[i] = (r[i] << 1) | (r[i-1] >> 31);
        r[0] = (r[0] << 1) | bit;
        int ge = 1;
        if (!r[NL]) for (int i = NL-1; i >= 0; i--) if (r[i] != b.d[i]) { ge = r[i] > b.d[i]; break; }
        if (ge) {
            int64_t c = 0;
            for (int i = 0; i <= NL; i++) {
                c += (int64_t)r[i] - (i < NL ? (int64_t)b.d[i] : 0);
                r[i] = (uint32_t)c; c >>= 32;
            }
            if (k >= 32*NL) die("overflow in div");
            q.d[k/32] |= 1u << (k%32);
        }
    }
    int inex = 0; for (int i = 0; i <= NL; i++) if (r[i]) inex = 1;
    return finish(q, s, inex, up);
}
static fx fhalf(fx a) {                     /* floor(a/2) */
    uint32_t top = a.d[NL-1] & 0x80000000u;
    for (int i = 0; i < NL-1; i++) a.d[i] = (a.d[i] >> 1) | (a.d[i+1] << 31);
    a.d[NL-1] = (a.d[NL-1] >> 1) | top; return a;
}
static fx fsqrt_lo(fx v) {                  /* largest s with ceil(s*s) <= v, v < 2^120 */
    if (neg(&v)) die("sqrt of negative");
    if (fcmp(v, fpow2(120)) >= 0) die("sqrt range");
    fx s = FX0;
    for (int k = 32*FL + 60; k >= 0; k--) {
        fx t = s; t.d[k/32] |= 1u << (k%32);
        if (fcmp(fmul(t, t, 1), v) <= 0) s = t;
    }
    return s;
}
static fx fsqrt_hi(fx v) {
    fx s = fsqrt_lo(v);
    while (fcmp(fmul(s, s, 0), v) < 0) s = fadd(s, ulp());
    return s;
}

/* ---------- interval layer ---------- */
static fx fmin2(fx a, fx b) { return fcmp(a, b) < 0 ? a : b; }
static fx fmax2(fx a, fx b) { return fcmp(a, b) > 0 ? a : b; }
static iv pt(fx a) { iv r; r.lo = r.hi = a; return r; }
static iv I(int64_t n) { return pt(fint(n)); }
static iv add(iv a, iv b) { a.lo = fadd(a.lo, b.lo); a.hi = fadd(a.hi, b.hi); return a; }
static iv nega(iv a) { iv r; r.lo = fneg(a.hi); r.hi = fneg(a.lo); return r; }
static iv sub(iv a, iv b) { return add(a, nega(b)); }
static iv mul(iv a, iv b) {
    iv r;
    r.lo = fmin2(fmin2(fmul(a.lo,b.lo,0), fmul(a.lo,b.hi,0)), fmin2(fmul(a.hi,b.lo,0), fmul(a.hi,b.hi,0)));
    r.hi = fmax2(fmax2(fmul(a.lo,b.lo,1), fmul(a.lo,b.hi,1)), fmax2(fmul(a.hi,b.lo,1), fmul(a.hi,b.hi,1)));
    return r;
}
static int pos(iv a) { return !neg(&a.lo) && !iszero(&a.lo); }
static int isneg(iv a) { return neg(&a.hi); }
static int lt(iv a, iv b) { return fcmp(a.hi, b.lo) < 0; }
static iv dv(iv a, iv b) {
    if (!pos(b)) { if (!isneg(b)) die("interval division by 0"); a = nega(a); b = nega(b); }
    iv r;
    r.lo = fdiv(a.lo, neg(&a.lo) ? b.lo : b.hi, 0);
    r.hi = fdiv(a.hi, neg(&a.hi) ? b.hi : b.lo, 1);
    return r;
}
static iv di(iv a, int64_t n) { return dv(a, I(n)); }
static iv mi(iv a, int64_t n) { return mul(a, I(n)); }
static iv rat(int64_t p, int64_t q) { return di(I(p), q); }
static iv sqr(iv a) {
    if (neg(&a.lo) && !neg(&a.hi)) {
        iv r; fx m = fmax2(fneg(a.lo), a.hi); r.lo = FX0; r.hi = fmul(m, m, 1); return r;
    }
    if (neg(&a.hi)) a = nega(a);
    iv r; r.lo = fmul(a.lo, a.lo, 0); r.hi = fmul(a.hi, a.hi, 1); return r;
}
static iv sq(iv a) { iv r; r.lo = fsqrt_lo(a.lo); r.hi = fsqrt_hi(a.hi); return r; }
static fx mag(iv a) { return fmax2(neg(&a.lo) ? fneg(a.lo) : a.lo, neg(&a.hi) ? fneg(a.hi) : a.hi); }
static iv widen(iv a, fx e) { a.lo = fsub(a.lo, e); a.hi = fadd(a.hi, e); return a; }
static iv hull(iv a, iv b) { iv r; r.lo = fmin2(a.lo, b.lo); r.hi = fmax2(a.hi, b.hi); return r; }

/* ---------- elementary functions ---------- */
/* atan at a point: 5 halvings q -> q/(1+sqrt(1+q^2)), then the alternating series;
 * |q| <= tan(pi/64) < 1/20 and the remainder is at most the first omitted term. */
static iv atan_pt(fx x) {
    iv q = pt(x);
    for (int k = 0; k < 5; k++) q = dv(q, add(I(1), sq(add(I(1), sqr(q)))));
    if (fcmp(mag(q), rat(1, 20).lo) > 0) die("atan range");
    iv q2 = sqr(q), p = q, s = q;
    int n = 1;
    for (; n < 36; n++) { p = nega(mul(p, q2)); s = add(s, di(p, 2*n+1)); }
    p = mul(p, q2);
    return mi(widen(s, mag(p)), 32);
}
static iv at(iv x) { return hull(atan_pt(x.lo), atan_pt(x.hi)); }   /* monotone */
static iv PI_, LN2;
/* 2 atanh(z), |z| <= 1/3; tail <= 2 |z|^{2n+1}/((2n+1)(1-z^2)) <= |z|^{2n+1} for n >= 2 */
static iv atanh2(iv z) {
    if (fcmp(mag(z), rat(1, 3).hi) > 0) die("atanh range");
    iv z2 = sqr(z), p = z, s = z; int n = 1;
    for (; n < 90; n++) { p = mul(p, z2); s = add(s, di(p, 2*n+1)); }
    p = mul(p, z2);
    return widen(mi(s, 2), mag(p));
}
static iv ln_pt(fx v) {
    if (neg(&v) || iszero(&v)) die("log of nonpositive");
    int k = 0; iv m = pt(v);
    while (fcmp(m.lo, rat(3, 2).lo) > 0) { m = mul(m, pt(fpow2(-1))); k++; }
    while (fcmp(m.hi, rat(3, 4).lo) < 0) { m = add(m, m); k--; }
    return add(atanh2(dv(sub(m, I(1)), add(m, I(1)))), mi(LN2, k));
}
static iv ln(iv x) { return hull(ln_pt(x.lo), ln_pt(x.hi)); }       /* monotone */
/* sin, cos: Taylor at the midpoint c with |c| <= 16, then |f(x)-f(c)| <= |x-c| */
static void sincos(iv x, iv *s, iv *c) {
    fx m = fhalf(fadd(x.lo, x.hi));
    fx rad = fmax2(fsub(x.hi, m), fsub(m, x.lo));
    if (fcmp(mag(pt(m)), fint(16)) > 0) die("sincos range");
    iv X = pt(m), p = I(1), S = I(0), C = I(1);
    int n = 1;
    for (; n < 140; n++) {                  /* p = x^n/n! */
        p = di(mul(p, X), n);
        switch (n & 3) { case 1: S = add(S,p); break; case 2: C = sub(C,p); break;
                         case 3: S = sub(S,p); break; default: C = add(C,p); }
    }
    p = di(mul(p, X), n);                   /* Lagrange: next terms n = 140, 141 */
    fx e = fadd(fadd(mag(p), ulp()), rad);  /* |x|/141 < 1, so |p_140| bounds both */
    *s = widen(S, e); *c = widen(C, e);
}
/* exp at |x| <= 16: Taylor of x/2^10, remainder <= 2 * first omitted term, squarings */
static iv ex(iv x) {
    if (fcmp(mag(x), fint(16)) > 0) die("exp range");
    iv y = mul(x, pt(fpow2(-10))), p = I(1), s = I(1); int n = 1;
    for (; n < 45; n++) { p = di(mul(p, y), n); s = add(s, p); }
    p = di(mul(p, y), n); fx e = mag(p); s = widen(s, fadd(e, e));
    for (int k = 0; k < 10; k++) s = sqr(s);
    return s;
}

/* ---------- arg Gamma(i m), 0 < m <= 4 ---------- */
#define SH 40                 /* recurrence shift */
#define KB 24                 /* Stirling terms */
static iv BC[KB+2];           /* B_{2k}/(2k(2k-1)) */
static void bernoulli(void) {
    /* tangent numbers T_k (exact integers), B_{2k} = (-1)^{k-1} 2k T_k/(4^k (4^k - 1)) */
    iv T[KB+3]; int n = KB + 1;
    T[1] = I(1);
    for (int k = 2; k <= n; k++) T[k] = mi(T[k-1], k-1);
    for (int k = 2; k <= n; k++)
        for (int j = k; j <= n; j++) T[j] = add(mi(T[j-1], j-k), mi(T[j], j-k+2));
    for (int k = 1; k <= n; k++) {
        iv p = pt(fpow2(2*k)), b = dv(dv(mi(T[k], 2*k), p), sub(p, I(1)));
        if (!(k & 1)) b = nega(b);
        BC[k] = di(b, (int64_t)2*k*(2*k-1));
    }
}
static iv arg_gamma(iv m) {
    if (!pos(m) || fcmp(m.hi, fint(4)) > 0) die("arg_gamma range");
    /* Im log Gamma(z), z = SH + i m */
    iv n2 = add(I(SH*SH), sqr(m)), th = at(di(m, SH));
    iv r = sub(add(mul(rat(2*SH-1, 2), th), mul(m, di(ln(n2), 2))), m);
    cv w; w.re = dv(I(SH), n2); w.im = nega(dv(m, n2));      /* 1/z */
    cv w2; w2.re = sub(sqr(w.re), sqr(w.im)); w2.im = mi(mul(w.re, w.im), 2);
    cv p = w;
    for (int k = 1; k <= KB; k++) {
        r = add(r, mul(BC[k], p.im));
        cv q; q.re = sub(mul(p.re,w2.re), mul(p.im,w2.im)); q.im = add(mul(p.re,w2.im), mul(p.im,w2.re));
        p = q;
    }
    /* |R| <= |B_{2n}|/(2n(2n-1)|z|^{2n-1}) sec^{2n}(arg z/2), n = KB+1; the secant factor
     * is < 2 because arg z <= 1/10; |z|^{-(2n-1)} <= |Re p| + |Im p|. */
    fx e = fmul(mag(BC[KB+1]), fadd(mag(p.re), mag(p.im)), 1);
    r = widen(r, fadd(e, e));
    r = sub(r, mul(PI_, rat(1, 2)));                         /* arg(i m) */
    for (int k = 1; k < SH; k++) r = sub(r, at(di(m, k)));
    return r;
}

/* ---------- K_{im}(x) and (x/2) K'_{im}(x), both divided by |Gamma(im)| ---------- */
#define NF 60
static void bess(iv m, iv phase, iv x, iv *K, iv *D) {
    iv y = di(sqr(x), 4), m2 = sqr(m);
    if (fcmp(y.hi, fint(1000)) > 0) die("bess range");       /* y/NF^2 < 1/2 */
    cv c, h, g; c.re = I(1); c.im = I(0); h = c; g.re = I(0); g.im = I(0);
    for (int n = 1; n <= NF; n++) {        /* c_n = c_{n-1} y (n + i m)/(n (n^2 + m^2)) */
        iv f = dv(y, mi(add(I((int64_t)n*n), m2), n)); cv t;
        t.re = mul(f, sub(mi(c.re, n), mul(c.im, m)));
        t.im = mul(f, add(mi(c.im, n), mul(c.re, m)));
        c = t;
        h.re = add(h.re, c.re); h.im = add(h.im, c.im);
        g.re = add(g.re, mi(c.re, n)); g.im = add(g.im, mi(c.im, n));
    }
    fx e = fadd(mag(c.re), mag(c.im));     /* term ratios <= 1/2: tail <= last term */
    h.re = widen(h.re, e); h.im = widen(h.im, e);
    e = fmul(e, fint(NF), 1);
    g.re = widen(g.re, e); g.im = widen(g.im, e);
    iv s, k; sincos(sub(phase, mul(m, ln(di(x, 2)))), &s, &k);
    *K = sub(mul(k, h.re), mul(s, h.im));
    iv hm = di(m, 2);                      /* -(i m/2) H + y H_y */
    iv dr = add(g.re, mul(hm, h.im)), di_ = sub(g.im, mul(hm, h.re));
    *D = sub(mul(k, dr), mul(s, di_));
}

/* ---------- one evaluation at coupling a ---------- */
/* K_{im} > 0 on [x, inf): beyond x = m by convexity (paper), on [x, m] by subdivision. */
static int kpos(iv m, iv ph, fx lo, fx hi, int depth) {
    iv X, K, D; X.lo = lo; X.hi = hi;
    bess(m, ph, X, &K, &D);
    if (pos(K)) return 1;
    if (isneg(K)) return -1;
    if (depth == 0) return 0;
    fx mid = fhalf(fadd(lo, hi));
    int r = kpos(m, ph, lo, mid, depth-1); if (r != 1) return r;
    return kpos(m, ph, mid, hi, depth-1);
}
#define NB 160                /* ball series order (even) */
static long pieces;
/* interior data: *u ~ G > 0 and *q = a F + G at the matching radius T (common positive factor) */
static int upos(iv *U, fx lo, fx hi, fx tail, int depth) {   /* u(rho)/rho > 0 on [lo,hi] */
    iv X, s = I(0); X.lo = lo; X.hi = hi; X = sqr(X);
    for (int n = NB-1; n >= 1; n -= 2) s = add(mul(s, X), U[n]);
    s = widen(s, tail); pieces++;
    if (pos(s)) return 1;
    if (isneg(s)) return -1;
    if (!depth) return 0;
    fx mid = fhalf(fadd(lo, hi));
    int r = upos(U, lo, mid, tail, depth-1); if (r != 1) return r;
    return upos(U, mid, hi, tail, depth-1);
}
static int interior(int ball, iv a, iv T, int full, iv *u, iv *q) {
    if (!ball) {                            /* a tan th + 1 = w cot w, w = sqrt(a^2 - 2aT) < pi */
        iv w = sq(sub(sqr(a), mi(mul(a, T), 2))), s, c;
        if (!lt(w, PI_)) return 0;
        sincos(w, &s, &c); if (!pos(s)) die("shell interior sign");
        *u = s; *q = mul(w, c); return 1;
    }
    /* rho = r/B: (n-1)U_n = (3a/2)W_{n-1} - (a/2)W_{n-3}, (n+1)W_n = (2B-3a/2)U_{n-1} + (a/2)U_{n-3} */
    iv U[NB+1], W[NB+1], h = di(a, 2), h3 = mi(h, 3), k = sub(mi(T, 2), h3);
    if (fcmp(add(mi(a, 2), mi(T, 2)).hi, fint(39)) > 0) die("ball range");
    U[0] = I(0); W[0] = I(0); U[1] = I(1);
    for (int n = 1; n <= NB; n++) {
        iv z = I(0);
        if (n > 1) U[n] = di(sub(mul(h3, W[n-1]), n >= 3 ? mul(h, W[n-3]) : z), n-1);
        W[n] = di(add(mul(k, U[n-1]), n >= 3 ? mul(h, U[n-3]) : z), n+1);
    }
    /* M_n = max(|U_n|,|W_n|) obeys M_n <= (1/2) max(M_{n-1}, M_{n-3}) for n > NB, since (NB = 160)
     * (2a + 2B)/(n-1) <= 1/2; hence the tail is at most 3 max(M_{NB-2}, M_{NB-1}, M_NB). */
    fx t = FX0; for (int n = NB-2; n <= NB; n++) t = fmax2(t, fmax2(mag(U[n]), mag(W[n])));
    t = fmul(t, fint(3), 1);
    iv su = I(0), sv = I(0);
    for (int n = 0; n <= NB; n++) { su = add(su, U[n]); sv = add(sv, W[n]); }
    su = widen(su, t); sv = widen(sv, t);
    if (full) { int r = upos(U, FX0, fint(1), t, 12); if (r != 1) return 0; }
    else if (!pos(su)) return 0;
    *u = su; *q = add(mul(a, sv), su); return 1;
}
/* +1: th_reg > th_D (a < a_c); -1: th_reg < th_D (a > a_c); 0 undecided or wrong branch.
 * full = 1 performs all node checks and is the only mode used for a certified statement.
 * full = 2 (coarse search) reads any missing node check as 'a too large'; full = 0 (fine search)
 * skips the node checks.  Search modes only steer the root search: both final ends are redone with full = 1. */
static iv dval;                 /* value of the matching function, for steering only */
static int side(int ball, fx af, iv T, int full) {
    iv a = pt(af), u, q, K, D;
    int bad = full == 1 ? 0 : -1;
    if (!interior(ball, a, T, full, &u, &q)) return bad;
    iv m = mi(sq(sub(sqr(a), I(1))), 2), ph = arg_gamma(m), x = sq(mi(mul(a, T), 8));
    bess(m, ph, x, &K, &D);
    if (full) {
        if (lt(x, m)) {
            fx lo = x.lo, step = fhalf(fhalf(fhalf(fhalf(fsub(m.hi, lo)))));
            step = fadd(step, ulp());
            for (int i = 0; i < 16; i++) { fx hi = fadd(lo, step); pieces++;
                if (kpos(m, ph, lo, hi, full == 1 ? 10 : 2) != 1) return bad;
                lo = hi; }
            if (fcmp(lo, m.hi) < 0) die("node cover");
        } else if (!pos(K)) return bad;
    } else if (!pos(K)) return -1;
    iv d = sub(mul(q, K), mul(u, D));       /* sign of (a tan th_reg + 1) - (x/2) K'/K */
    dval = d;
    return pos(d) ? 1 : isneg(d) ? -1 : 0;
}

/* ---------- output ---------- */
static void dec(fx v, int nd, int up, char *out) {   /* 0 <= v < 2^32, directed */
    if (neg(&v)) die("dec sign");
    char dg[80]; uint32_t ip = v.d[FL]; for (int i = FL+1; i < NL; i++) if (v.d[i]) die("dec range");
    v.d[FL] = 0;
    for (int i = 0; i < nd; i++) {
        uint64_t c = 0;
        for (int j = 0; j <= FL; j++) { c += (uint64_t)v.d[j]*10; v.d[j] = (uint32_t)c; c >>= 32; }
        dg[i] = (char)v.d[FL]; v.d[FL] = 0;
    }
    if (up && !iszero(&v)) { int i = nd-1; while (i >= 0 && dg[i] == 9) dg[i--] = 0; if (i >= 0) dg[i]++; else ip++; }
    int n = sprintf(out, "%u.", ip); for (int i = 0; i < nd; i++) out[n++] = (char)('0' + dg[i]); out[n] = 0;
}
static void show(const char *name, iv v, int nd) {
    char a[120], b[120]; int s = neg(&v.lo);
    if (s) { if (!isneg(v)) die("show sign"); v = nega(v); }
    dec(v.lo, nd, 0, a); dec(v.hi, nd, 1, b);
    if (s) printf("%s in [-%s, -%s]\n", name, b, a); else printf("%s in [%s, %s]\n", name, a, b);
}

#define BITS 150
static iv crit(int ball, iv T) {            /* certified bracket of a_c, width 2^-BITS */
    fx lo = rat(33, 32).lo, hi = fadd(lo, fpow2(-1));           /* start [33/32, 49/32] */
    if (side(ball, lo, T, 1) != 1) die("left end of search");
    if (side(ball, hi, T, 2) != -1) die("right end of search");
    for (int k = 0; k < 8; k++) {           /* coarse bisection with node checks */
        fx mid = fhalf(fadd(lo, hi)); int s = side(ball, mid, T, 2);
        if (s == 0) die("undecided sign");
        if (s > 0) lo = mid; else hi = mid;
    }
    /* secant steps; they only propose the bracket, which is then certified from scratch */
    fx x0 = lo, x1 = hi; side(ball, x0, T, 0); fx d0 = dval.lo;
    for (int k = 0; k < 12; k++) {
        side(ball, x1, T, 0); fx d1 = dval.lo, dx = fsub(x1, x0);
        if (neg(&dx)) dx = fneg(dx);
        if (fcmp(dx, fpow2(-100)) < 0) break;
        iv den = pt(fsub(d1, d0)), st = dv(mul(pt(d1), pt(fsub(x1, x0))), den);
        x0 = x1; d0 = d1; x1 = fsub(x1, st.lo);
    }
    lo = fsub(x1, fpow2(-BITS-1)); hi = fadd(x1, fpow2(-BITS-1));
    pieces = 0;
    if (side(ball, lo, T, 1) != 1) die("certificate at a_lo");
    if (side(ball, hi, T, 1) != -1) die("certificate at a_hi");
    iv r; r.lo = lo; r.hi = hi; return r;
}
static iv lambda0(iv a, iv T, iv *tau, iv *ths) {
    iv s, c; sincos(a, &s, &c); iv ct = dv(c, s), nu = sq(sub(sqr(a), I(1)));
    *ths = at(sub(ct, dv(I(1), a)));
    /* tau* = (1/nu)[pi + atan(a cot a/nu) - atan((a T + 1)/nu)] */
    *tau = dv(sub(add(PI_, at(dv(mul(a, ct), nu))), at(dv(add(mul(a, T), I(1)), nu))), nu);
    return ex(*tau);
}

int main(void) {
    LN2 = atanh2(rat(1, 3));
    PI_ = sub(mi(at(rat(1, 5)), 16), mi(at(rat(1, 239)), 4));     /* Machin */
    bernoulli();
    printf("cert_wp18_dirac: fixed point 256+256 bits, outward rounding, no floating point\n");
    printf("inputs (exact decimals): alpha^-1 = 137.035999084, reduced Compton length = 386.15926796 fm\n\n");
    printf("[1] self checks\n");
    show("pi", PI_, 60); show("ln 2", LN2, 60);
    { iv s, c; sincos(di(PI_, 6), &s, &c); show("sin(pi/6)", s, 60);
      show("exp(1)", ex(I(1)), 60); show("12 B_2/2", mi(BC[1], 12), 60);
      /* |Gamma| drops out; the phase obeys arg Gamma(im) + pi/2 -> 0 as m -> 0 */
      show("-arg Gamma(i)", nega(arg_gamma(I(1))), 50); }
    const int64_t R10[] = {5, 10, 20, 40, 70, 85, 100, 120, 150, 200}; enum { NR = 10 };
    iv A[2][NR], Z[2][NR], alinv = rat(137035999084LL, 1000000000LL), f = sq(rat(5, 3)), Tmax = I(0);
    printf("\n[2] critical coupling a_c = Z_crit alpha and Z_crit at fixed R_rms\n");
    for (int i = 0; i < NR; i++) for (int b = 0; b < 2; b++) {
        iv T = rat(R10[i]*10000000LL, 38615926796LL);
        if (b) T = mul(T, f);
        A[b][i] = crit(b, T); Z[b][i] = mul(A[b][i], alinv);
        if (b) Tmax = T;
        char nm[80];
        printf("R_rms = %d.%d fm, %s, node-check pieces = %ld\n", (int)(R10[i]/10), (int)(R10[i]%10), b ? "ball" : "shell", pieces);
        sprintf(nm, "  a_c   "); show(nm, A[b][i], 42);
        sprintf(nm, "  Z_crit"); show(nm, Z[b][i], 40);
        fflush(stdout);
    }
    printf("\n[3] shell minus ball at equal R_rms (certified positive)\n");
    for (int i = 0; i < NR; i++) {
        iv d = sub(Z[0][i], Z[1][i]); if (!pos(d)) die("shell > ball");
        char nm[80]; sprintf(nm, "R_rms = %d.%d fm: dZ", (int)(R10[i]/10), (int)(R10[i]%10)); show(nm, d, 20);
    }
    for (int b = 0; b < 2; b++) for (int i = 0; i+1 < NR; i++) if (!lt(Z[b][i], Z[b][i+1])) die("monotone");
    printf("Z_crit increasing along the table: PASS (shell and ball)\n");
    printf("\n[4] constants of Theorem W\n");
    const int64_t am[] = {150, 137, 130, 125}; 
    for (int i = 0; i < 4; i++) {
        iv tau, th, L = lambda0(rat(am[i], 100), rat(1, 10), &tau, &th);
        printf("a_max = %d.%02d, T_max = 0.1\n", (int)(am[i]/100), (int)(am[i]%100));
        show("  theta_s", th, 30); show("  tau*   ", tau, 30); show("  Lambda0", L, 30);
        if (!lt(rat(3, 2), L)) die("ball ratio 3/2 < Lambda0");
    }
    if (!lt(A[0][NR-1], rat(137, 100))) die("a_c(20 fm) < 1.37");
    if (!lt(Tmax, rat(1, 10))) die("ball radius at 20 fm < 0.1");
    printf("a_c(shell, 20 fm) < 1.37 < 1.5: PASS\n");
    printf("ball radius at R_rms = 20 fm is below T_max = 0.1: PASS\n");
    printf("ball ratio T/S_h = 3/2 < Lambda0 in all rows: PASS\n");
    printf("\nALL CHECKS PASSED\n");
    return 0;
}
