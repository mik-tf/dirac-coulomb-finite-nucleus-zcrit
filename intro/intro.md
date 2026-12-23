---
title: "How much charge can an atom hold? An introduction to the critical charge of a finite nucleus"
description: "A plain-language companion introduction to The critical charge of the Dirac equation with a finite nucleus."
author: "Michaël Perreault"
date: "2026-12-23"
format: "article"
mainfont: "Latin Modern Roman"
mainfontoptions: "SmallCapsFont=Latin Modern Roman Caps"
sansfont: "Latin Modern Sans"
monofont: "Latin Modern Mono"
greekfont: "cmunrm.otf"
greekfontoptions: "BoldFont=cmunbx.otf,ItalicFont=cmunti.otf,BoldItalicFont=cmunbi.otf"
toc: false
header_footer_policy: "all"
footer: "© 2026 Michaël Perreault · CC BY 4.0"
pageof: true
date_footer: "YYYY-MM-DD"
header_title: "How much charge can an atom hold?"
---

Michaël Perreault, ORCID 0009-0003-0017-7658, Independent researcher.

**Abstract.** This companion introduction explains the ideas behind *The critical charge of the Dirac equation with a finite nucleus: comparison theorems and a certified table*: why the point nucleus fails at charge 137, how the size of the nucleus moves the limit to about 170, how the shape of the nucleus enters, and what it means to prove a number to 40 decimals.

**Keywords.** Dirac equation; critical charge; superheavy nuclei; finite nuclear size; charge distribution; certified computation.

*Version 1.0.1, 2026-12-23. DOI: [10.5281/zenodo.25571369](https://doi.org/10.5281/zenodo.25571369). This text is licensed under CC BY 4.0.*

# The question {#sec.question}

An electron bound to a nucleus of charge $Z$ sits lower and lower in energy as $Z$ grows. For heavy nuclei the electron is relativistic and the right equation is Dirac's. If the nucleus is a point, the lowest energy is
$$E=mc^2\sqrt{1-(Z\alpha)^2},\qquad \alpha\approx\frac1{137.036},$$
and the formula breaks down once $Z\alpha$ exceeds 1, that is, beyond charge 137.

Real nuclei are not points. Pomeranchuk and Smorodinsky pointed out in 1945 that a finite size removes the breakdown [PS45]. The energy keeps falling smoothly past 137, crosses zero, and at some larger charge reaches $-mc^2$. There it meets the lower continuum, the band of negative-energy states of the Dirac equation. This charge is the *critical charge* $Z_{\rm crit}$. Beyond it the lowest state is no longer an ordinary bound state, and physicists expect the vacuum itself to become unstable and emit positrons [ZP72; RG77].

The paper asks two questions. How does the critical charge depend on the way the charge is spread inside the nucleus? And can its value be proved, not only computed?

# The angle {#sec.angle}

The unknown in the Dirac equation is a pair of functions $u(r)$ and $v(r)$ of the distance $r$ from the centre. The paper follows only their ratio, through the angle $\theta$ with $\tan\theta=v/u$. This angle obeys one first-order equation, and a stronger attraction always turns it further down.

At the critical energy there is a special angle $\theta_D(r)$ outside the nucleus, which belongs to the solution that dies away at infinity. It acts as a watershed. If the angle coming out of the nucleus lies above it, the charge is below critical. If it lies below, the charge is above critical. The critical charge is the single value at which the two angles agree.

Much follows from this picture. A nucleus that attracts more strongly at every distance has a smaller critical charge. Swelling a nucleus raises its critical charge. And the critical charge is above 137.036 for every nucleus of finite extent covered by the paper.

# The shapes {#sec.shapes}

Take two nuclei with the same total charge and the same root-mean-square radius, the size that electron scattering mainly measures. In the first, all the charge sits on a thin sphere: the *shell*. In the second it fills a *ball* evenly. The ball must then have a larger outer radius, by the factor $\sqrt{5/3}\approx1.29$, but it also has charge near the centre.

Which one holds the electron more weakly? The electron near the centre feels the average of $1/r$ over the charge, and at fixed root-mean-square radius this average is smallest for the shell. That suggests the shell needs the most charge to become critical. It is only a suggestion, because farther out the comparison goes the other way: near the shell radius the shell attracts more strongly than the ball.

# The result {#sec.result}

The paper proves that the shell does have the largest critical charge in two situations.

1. For any fixed shape other than the shell, once the nucleus is small enough.
2. For any shape that does not concentrate too much charge near the centre, with explicit constants. This covers the uniform ball at every root-mean-square radius up to 20 fm, well beyond the size of real nuclei.

The proof slides the charge gradually from the shell to the other shape and shows that the angle moves down at every step. The key is a convexity property. It holds as long as the angle has not turned too far inside the nucleus, and this is where the two restrictions come from. Whether the shell wins without any restriction is left open as a conjecture. Floating-point computations for 949 mixtures of two shells found no exception, but such computations are not a proof.

# The numbers {#sec.numbers}

The paper also encloses the critical charge of the shell and of the ball at ten sizes. Four of them, cut after four decimals:

| root-mean-square radius | shell | ball |
|---:|---:|---:|
| 0.5 fm | 151.3557 | 151.3237 |
| 7 fm | 169.8609 | 169.7333 |
| 10 fm | 174.6644 | 174.5022 |
| 20 fm | 187.2268 | 186.9544 |

: Critical charges of the shell and the ball at four sizes, cut after four decimals.

Figure 1 shows all ten sizes, with the small gap between the two shapes drawn separately.

```{=latex}
\floatplacement{figure}{H}
```

![The critical charge of the shell and of the ball at equal root-mean-square radius (top), and shell minus ball (bottom). The lines only join the ten proved points.](../figures/shell_ball.png){width=80%}

The gap is small compared with the change that comes from the size of the nucleus.

Each value is known to lie in an interval of width $10^{-40}$. The program that proves this uses only whole-number arithmetic and rounds every step outwards, so rounding cannot spoil the conclusion. It does not trust the search that found the number. It checks that the angle is above the watershed at one end of the interval and below it at the other.

# Concluding remarks {#sec.conclusion}

The critical charge of a finite nucleus is the unique root of an explicit matching condition, and this makes different nuclear shapes comparable by proof. The paper builds on known ingredients: the matching equation for a shell [ZP72; DRT08], and a published table that already showed shells above balls of the same outer radius [DRT08]. It adds the watershed criterion with its unique root, the comparison between shapes at equal root-mean-square radius, and intervals for the critical charge that are proved to 40 decimals.

These results describe one electron in the field of a bare nucleus. In a real atom the other electrons screen the nucleus, and quantum corrections shift the energy; the estimates that include such effects lie near 172 or 173 [SMR74; RKMRG16].

# Use of AI {#sec.ai .unnumbered}

Claude (Anthropic) and Gemini (Google) were used in December 2026, under the author's direction, for drafting, figures and checks.

# Read the research paper {#sec.read .unnumbered}

This introductory text accompanies *The critical charge of the Dirac equation with a finite nucleus: comparison theorems and a certified table*, by Michaël Perreault, published with its code and data at <https://github.com/mik-tf/dirac-coulomb-finite-nucleus-zcrit>.

# References {#sec.references .unnumbered}

- **[DRT08]** D. A. Dicus, W. W. Repko, V. L. Teplitz, *Critical charges on strange quark nuggets and other extended objects*, Phys. Rev. D **78** (2008), 094006, doi:10.1103/PhysRevD.78.094006, arXiv:0808.1739.
- **[PS45]** I. Pomeranchuk, Ya. Smorodinsky, *On energy levels in systems with $Z>137$*, J. Phys. USSR **9** (1945), 97.
- **[RG77]** J. Reinhardt, W. Greiner, *Quantum electrodynamics of strong fields*, Rep. Prog. Phys. **40** (1977), 219-295, doi:10.1088/0034-4885/40/3/001.
- **[RKMRG16]** J. Rafelski, J. Kirsch, B. Müller, J. Reinhardt, W. Greiner, *Probing QED vacuum with heavy ions*, arXiv:1604.08690 (2016).
- **[SMR74]** G. Soff, B. Müller, J. Rafelski, *Precise values for critical fields in quantum electrodynamics*, Z. Naturforsch. A **29** (1974), 1267-1275, doi:10.1515/zna-1974-0905.
- **[ZP72]** Ya. B. Zeldovich, V. S. Popov, *Electronic structure of superheavy atoms*, Sov. Phys. Usp. **14** (1972), 673-694, doi:10.1070/PU1972v014n06ABEH004735.
