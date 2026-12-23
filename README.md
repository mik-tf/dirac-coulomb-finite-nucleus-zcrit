# The critical charge of the Dirac equation with a finite nucleus: comparison theorems and a certified table

Michaël Perreault (ORCID 0009-0003-0017-7658), Independent researcher.

Version 1.0.1, 2026-12-23.

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25571369.svg)](https://doi.org/10.5281/zenodo.25571369)
(DOI: [10.5281/zenodo.25571369](https://doi.org/10.5281/zenodo.25571369))

## Main results

For a nucleus with a spherical charge law of compact support, the critical coupling is the value of Z alpha at which the lowest 1s Dirac level reaches the lower continuum. The paper proves:

- it is the unique root of a matching condition with the decaying exterior solution, and the threshold at which the lowest eigenvalue of the channel leaves the gap;
- it is larger than 1, monotone in the potential and under dilation, and bounded on both sides by the critical couplings of two explicit shells;
- at fixed root-mean-square radius R, the uniform shell has the largest critical charge for every fixed shape once R is small enough, and for every charge law satisfying a stated ratio condition, which covers the uniform ball for all R up to 20 fm.

It also encloses the critical charge of the shell and of the ball at ten radii from 0.5 to 20 fm, in intervals of width 10^-40. At R = 7 fm the values are 169.86091... (shell) and 169.73336... (ball).

The exact hypotheses are in the statements in the paper.

## Contents

- `paper.md`, `dirac-coulomb-finite-nucleus-zcrit.pdf`: the paper.
- `intro/`: a shorter introduction.
- `figures/`: the figure and the program that draws it.
- `code/`: the certifying program, its run script, and two floating-point checks.
- `results/`: program outputs, binary audit and checksums.
- `lean/`: Lean 4 development of some algebraic identities and inequalities used in the proofs.
- `PROVENANCE.md`: how the work was done.

## Verification

On Linux with gcc, Lean 4.36.0 and, for the floating-point programs, Python 3 with NumPy and mpmath:

```
bash code/run_cert.sh
cd lean && lake build && lake env lean DiracZcrit/Axioms.lean
cd .. && python3 code/two_shells.py > results/two_shells.txt
python3 code/crosscheck_mpmath.py > results/crosscheck_mpmath.txt
```

The certificate script ends with `ALL CHECKS PASSED`. The certificate covers the listed charge laws and radii only. The Lean development does not formalise the ODE existence and comparison analysis. The floating-point programs are checks and evidence, not part of the proof.

## Licenses

The paper, introduction and figures are under CC BY 4.0 (`LICENSE-paper.md`). The code is under the MIT license (`LICENSE`).
