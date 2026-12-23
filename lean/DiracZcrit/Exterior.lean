/-!
# Massless Coulomb exterior, kappa = -1, W = a

dG = G + a F, dF = -F - a G. Conserved Q = a N + 2 G F; for a = 1, G + F is constant
and d(G - F) = 2 (G + F). Zero Mathlib.
-/
open Lean.Grind
universe u
set_option linter.unusedSectionVars false
namespace DiracZcrit
variable {B : Type u} [CommRing B]

theorem conserved_Q (a G F dG dF : B)
    (hG : dG = G + a * F) (hF : dF = -F - a * G) :
    a * (2 * G * dG + 2 * F * dF) + 2 * (dG * F + G * dF) = 0 := by
  subst hG; subst hF; grind

theorem critical_sum (G F dG dF : B)
    (hG : dG = G + F) (hF : dF = -F - G) : dG + dF = 0 := by
  subst hG; subst hF; grind

theorem critical_diff (G F dG dF : B)
    (hG : dG = G + F) (hF : dF = -F - G) : dG - dF = 2 * (G + F) := by
  subst hG; subst hF; grind

end DiracZcrit
