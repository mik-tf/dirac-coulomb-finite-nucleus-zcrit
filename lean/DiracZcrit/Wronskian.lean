/-!
# Wronskian comparison identity (Lemma 3.3 of WP18)

d(G1 F2 - F1 G2) = (W1 - W2)(G1 G2 + F1 F2) for two solutions of the same kappa
with couplings W1, W2, including the mass term. Zero Mathlib.
-/
open Lean.Grind
universe u
set_option linter.unusedSectionVars false
namespace DiracZcrit
variable {B : Type u} [CommRing B]

theorem wronskian (k r W1 W2 G1 F1 G2 F2 dG1 dF1 dG2 dF2 : B)
    (h1 : dG1 = -k * G1 + W1 * F1) (h2 : dF1 = k * F1 + (2 * r - W1) * G1)
    (h3 : dG2 = -k * G2 + W2 * F2) (h4 : dF2 = k * F2 + (2 * r - W2) * G2) :
    dG1 * F2 + G1 * dF2 - (dF1 * G2 + F1 * dG2) = (W1 - W2) * (G1 * G2 + F1 * F2) := by
  subst h1; subst h2; subst h3; subst h4; grind

end DiracZcrit
