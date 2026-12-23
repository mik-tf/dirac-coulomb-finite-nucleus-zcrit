/-!
# Sign of d ln(N / r^2) for kappa = -1 (Section 7 of WP18)

With dG = G + W F, dF = -F + (2 r - W) G one has
  G dG + F dF - N = -2 F^2 + 2 r G F.
Massless (no 2 r term): -2 F^2, so N / r^2 is nonincreasing for every background.
Massive: the only positive contribution is 2 r G F, the window (n pi, n pi + arctan r).
Also the discrete step M >= s N / 3 behind Lemma 7.2 and the max ordering behind the
shell sandwich (Theorem 4.2), over Int. Zero Mathlib.
-/
open Lean.Grind
universe u
set_option linter.unusedSectionVars false
namespace DiracZcrit
variable {B : Type u} [CommRing B]

theorem window_massive (r W G F dG dF : B)
    (hG : dG = G + W * F) (hF : dF = -F + (2 * r - W) * G) :
    G * dG + F * dF - (G * G + F * F) = -2 * F * F + 2 * r * G * F := by
  subst hG; subst hF; grind

theorem window_massless (W G F dG dF : B)
    (hG : dG = G + W * F) (hF : dF = -F - W * G) :
    G * dG + F * dF - (G * G + F * F) = -2 * F * F := by
  subst hG; subst hF; grind

/-- d(M/s^3) numerator s N - 3 M is nonpositive once 3 M >= s N. -/
theorem convexity_step (s N M : Int) (h : s * N ≤ 3 * M) : s * N - 3 * M ≤ 0 := by
  omega

/-- Shell sandwich kernel: a charge at r' <= R sits no farther than R. -/
theorem max_mono (r r' R : Int) (h : r' ≤ R) : max r r' ≤ max r R := by
  omega

end DiracZcrit
