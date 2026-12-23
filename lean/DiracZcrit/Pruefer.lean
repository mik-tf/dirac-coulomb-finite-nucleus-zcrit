/-!
# Pruefer identities for the radial Dirac system at E = -1

System (1.1) of WP18 in t = ln r:
  dG = -k G + W F,   dF = k F + (2 r - W) G.
Derivatives are abstract ring elements tied by these equations, so every identity is a
polynomial identity over an arbitrary commutative ring. Zero Mathlib.
-/
open Lean.Grind
universe u
set_option linter.unusedSectionVars false
namespace DiracZcrit
variable {B : Type u} [CommRing B]

/-- Amplitude identity: (1/2) dN with N = G^2 + F^2, i.e. (1.3) in polynomial form. -/
theorem amplitude (k r W G F dG dF : B)
    (hG : dG = -k * G + W * F) (hF : dF = k * F + (2 * r - W) * G) :
    G * dG + F * dF = -k * G * G + k * F * F + 2 * r * G * F := by
  subst hG; subst hF; grind

/-- Angle identity: N dth = G dF - F dG, i.e. (1.2) in polynomial form. -/
theorem angle (k r W G F dG dF : B)
    (hG : dG = -k * G + W * F) (hF : dF = k * F + (2 * r - W) * G) :
    G * dF - F * dG = 2 * k * G * F + 2 * r * G * G - W * (G * G + F * F) := by
  subst hG; subst hF; grind

/-- Integrating factor behind the first variation formula (3.1):
if dN = L N and dy = -L y - dW then d(N y) = -N dW. -/
theorem first_variation (N y L dW dN dy : B)
    (hN : dN = L * N) (hy : dy = -L * y - dW) :
    dN * y + N * dy = -N * dW := by
  subst hN; subst hy; grind

end DiracZcrit
