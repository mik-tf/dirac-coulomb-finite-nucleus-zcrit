---
title: "The critical charge of the Dirac equation with a finite nucleus: comparison theorems and a certified table"
description: "Comparison theorems, a fixed-radius shell inequality and integer-arithmetic enclosures for the critical nuclear charge of the 1s Dirac state."
author: "Michaël Perreault"
date: "2026-12-23"
format: "article"
mainfont: "Latin Modern Roman"
mainfontoptions: "SmallCapsFont=Latin Modern Roman Caps"
sansfont: "Latin Modern Sans"
monofont: "DejaVu Sans Mono"
greekfont: "cmunrm.otf"
greekfontoptions: "BoldFont=cmunbx.otf,ItalicFont=cmunti.otf,BoldItalicFont=cmunbi.otf"
toc: false
header_footer_policy: "all"
footer: "© 2026 Michaël Perreault · CC BY 4.0"
pageof: true
date_footer: "YYYY-MM-DD"
header_title: "Critical charge for a finite nucleus"
header-includes:
  - \newtheorem{conjecture}{Conjecture}
---

Michaël Perreault, ORCID 0009-0003-0017-7658, Independent researcher.

**Abstract.** For a nucleus with a spherical charge law $\mu$, the critical coupling $a_c(\mu)$ is the value of $Z\alpha$ at which the lowest $1s_{1/2}$ Dirac level reaches the lower continuum. We treat charge laws of compact support and work with the Prüfer angle at energy $-mc^2$. We prove that $a_c(\mu)$ is the unique root of a matching condition with the decaying exterior solution, and that it is the threshold at which the lowest eigenvalue of the channel leaves the gap. We prove $a_c(\mu)>1$, monotonicity in the potential and under dilation, and a two-sided bound by the critical couplings of two explicit shells. For fixed root-mean-square radius $R$ we show that the uniform shell has the largest critical charge in two regimes: for every fixed shape once $R$ is small enough, and, with explicit constants, for every charge law whose support satisfies a stated ratio condition. The second result covers the uniform ball for all $R\le 20$ fm. Finally we enclose the critical charge of the shell and of the ball at ten radii from 0.5 to 20 fm, in intervals of width $10^{-40}$, with a program that uses only integer arithmetic. At $R=7$ fm the values are $169.86091\ldots$ for the shell and $169.73336\ldots$ for the ball.

**Keywords.** Dirac equation, critical charge, finite nucleus, Prüfer angle, comparison theorem, interval arithmetic.

*Version 1.0.1, 2026-12-23. DOI: [10.5281/zenodo.25571369](https://doi.org/10.5281/zenodo.25571369). CC BY 4.0; the accompanying code is MIT-licensed.*

# Introduction {#sec.intro}

The Dirac equation for an electron in the field of a point charge $Z$ has its lowest eigenvalue at $\sqrt{1-(Z\alpha)^2}$ in units of $mc^2$, and the formula stops making sense at $Z\alpha=1$. Pomeranchuk and Smorodinsky [PS45] observed that a nucleus of finite size removes this obstruction: the level continues to fall as $Z$ grows, and reaches $-mc^2$ at a critical charge $Z_{\rm crit}$ larger than $1/\alpha$. Pieper and Greiner [PG69] computed the inner shells of superheavy atoms for extended nuclei, and Zeldovich and Popov [ZP72] developed the theory of the supercritical regime and gave closed equations for simple cut-off potentials. Reinhardt and Greiner [RG77] review the physics. The closed-form equation for a potential that is constant inside the nucleus is discussed again in [KMNFLP15]. On the mathematical side, Klaus studied Dirac operators with several Coulomb singularities [Kla80] and coupling constant thresholds [Kla85]; min-max characterisations of the eigenvalues in the gap are due to Dolbeault, Esteban and Séré [DES00]; Esteban and Loss [EL07] treated self-adjointness by Hardy-Dirac inequalities; and Esteban, Lewin and Séré [ELS21a; ELS21b] studied Dirac-Coulomb operators with general charge distributions and their lowest eigenvalue. They also ask which nuclear shape binds the electron most strongly at a given total charge, and conjecture that it is the point charge [ELS22]; Ammari and Qiu [AQ26] prove this when the total charge satisfies $Z\alpha\le1$. The question of Section [6](#sec.rms) goes the other way: we fix the size and look for the shape that binds most weakly. We did not consult the originals of [PS45], [PG69] and [Kla80]; they are cited as reported in later literature.

The literature values of $Z_{\rm crit}$ are floating-point numbers for particular nuclear models; Section [7](#sec.cert) compares some of them with ours. This paper asks two questions. How does $Z_{\rm crit}$ depend on the charge law, in the sense of theorems? And can the numbers be proved?

**Results.** All charge laws are spherical with compact support. No electron screening, vacuum polarisation or self-energy is included.

1. The critical coupling is the unique root of a matching condition (Theorem \ref{thm:sep}), and it is exactly the coupling at which the lowest eigenvalue of the $1s_{1/2}$ channel reaches $-1$ (Section [3](#sec.spec)).
2. It exceeds 1, it is monotone in the potential and under dilation, and it lies between the critical couplings of the shell of harmonic-mean radius and of the shell of outer radius (Section [4](#sec.comp)).
3. For a shell it solves a scalar equation (Section [5](#sec.shell)). This equation is known [ZP72; DRT08; KMNFLP15]; what we add is the node condition that selects the correct root, and a proof, with an error term, of the small-radius law. The leading term of that law, $a_c-1\sim\pi^2/(2\ln^2(1/R))$, is classical and due to Popov and Zeldovich; see [ZP72] and the review [RVX10].
4. At fixed root-mean-square radius, the shell has the strictly largest critical coupling in the two regimes of Section [6](#sec.rms). That a shell needs more charge than a uniform ball of the same outer radius is visible in the computed table of Dicus, Repko and Teplitz [DRT08]. Searches of the public web, arXiv, OpenAlex, Crossref, Zenodo and GitHub on 2026-12-23 found no earlier theorem at equal root-mean-square radius. The general statement is left as a conjecture.
5. Section [7](#sec.cert) gives certified enclosures for shells and balls.

The proofs of the first four results are analytic, and only the table of the fifth rests on a computer.

# The critical coupling {#sec.sep}

## Setting {#sec.setting}

We use units $\hbar=m=c=1$, so lengths are in units of the reduced Compton wavelength $\lambda_C$. Let $\mu$ be a probability measure on $[0,\infty)$ with compact support, the law of the distance of the charge from the centre, and assume $\langle 1/r\rangle=\int s^{-1}\,d\mu(s)<\infty$. Put
$$\phi_\mu(r)=\int\frac{d\mu(s)}{\max(r,s)},\qquad V=-a\,\phi_\mu,\qquad W(r)=a\,r\,\phi_\mu(r),\qquad a=Z\alpha>0 .$$
By Newton's theorem $V$ is the potential energy of the electron. The function $\phi_\mu$ is continuous, positive and nonincreasing, $\phi_\mu(0)=\langle1/r\rangle$, and $\phi_\mu(r)=1/r$ for $r\ge R_{\max}:=\sup\mathrm{supp}\mu$. Hence $0<W\le a$, with $W=a$ outside the nucleus. We write $\delta_S$ for the uniform shell of radius $S$, for which $\phi=1/\max(r,S)$, and $R_{\rm rms}=(\int s^2d\mu)^{1/2}$. For the uniform ball of radius $B$, $\phi(r)=(3-r^2/B^2)/(2B)$ for $r\le B$ and $R_{\rm rms}=\sqrt{3/5}\,B$.

In the channel $\kappa=-1$ (the $s_{1/2}$ states) the radial equations at energy $E$ are
$$u'=\frac ur+(1+E-V)\,v,\qquad v'=-\frac vr+(1-E+V)\,u .$$
Let $t=\ln r$, let a prime denote $d/dt$ from now on, and write $u=\rho\cos\theta$, $v=\rho\sin\theta$, $N=\rho^2=u^2+v^2$. Then
$$\theta'=-\sin2\theta-W+r\big[(1-E)\cos^2\theta-(1+E)\sin^2\theta\big]. \tag{1}$$
At $E=-1$ this is
$$\theta'=-\sin2\theta+2r\cos^2\theta-W, \tag{2}$$
$$(\ln N)'=2\cos2\theta+2r\sin2\theta,\qquad \Big(\ln\frac N{r^2}\Big)'=4\sin\theta\,(r\cos\theta-\sin\theta). \tag{3}$$
The solution regular at the origin has $u\sim r$ and $\tan\theta\sim(1-E-a\phi_\mu(0))\,r/3$, so its angle $\theta_{\rm reg}$ satisfies $\theta_{\rm reg}(-\infty)=0$. We note two facts used throughout.

- *Barrier.* At $\theta=\pm\pi/2$ equation (1) gives $\theta'=-W-r(1+E)<0$ for $E\ge-1$. So an angle that reaches $-\pi/2$ passes below it and never returns, and $\theta_{\rm reg}<\pi/2$ for all $t$.
- *Comparison.* If $\theta_1,\theta_2$ solve (1) with $W_1\ge W_2$ and $\theta_1\le\theta_2$ at some time (or both are regular at the origin), then $\theta_1\le\theta_2$ later. The inequality is strict as soon as $W_1\not\equiv W_2$ on the elapsed interval. Indeed $d=\theta_1-\theta_2$ solves a linear equation $d'=c(t)\,d-(W_1-W_2)$ with $c$ continuous; for regular solutions the initial condition is at $t=-\infty$, where $c\to-2$ and $d\to0$.

With these two facts the critical coupling can be defined through the behaviour of the regular angle for large $t$.

```{=latex}
\begin{definition}[critical coupling]\label{def:ac}
```

$a_c(\mu)$ is the infimum of the $a>0$ for which $\theta_{\rm reg}(\cdot\,;a)$ at $E=-1$ takes a value below $-\pi/2$. The critical charge is $Z_{\rm crit}=a_c/\alpha$.

```{=latex}
\end{definition}
```

Crossing $-\pi/2$ means that $u$ has a zero. Section [3](#sec.spec) shows that this is the usual spectral definition.

## The exterior solution {#sec.exterior}

Let $T\ge R_{\max}$. For $r\ge T$, $E=-1$, elimination of $v$ gives $d^2u/dt^2=(1-a^2+2ar)\,u$. With $x=\sqrt{8ar}$ and $\nu=\sqrt{a^2-1}$ the decaying solution is
$$u=K_{2i\nu}(x),\qquad a\,v=\tfrac x2K_{2i\nu}'(x)-K_{2i\nu}(x), \tag{4}$$
with real order if $a<1$. It has $\tan\theta\sim-\sqrt{2r/a}$. Let $\theta_D(t;a)$ be its angle, on the branch with $\theta_D\to-\pi/2$ from above. By the barrier, $\theta_D(t)>-\pi/2$ for all $r\ge T$. Every other solution grows and has $\tan\theta\to+\infty$, so its angle tends to $\pi/2-n\pi$ from below for some integer $n$.

```{=latex}
\begin{theorem}[separatrix]\label{thm:sep}
```

Let $\mu$ have compact support, $T\ge R_{\max}$ and $E=-1$. Then $\theta_{\rm reg}$ crosses $-\pi/2$ if and only if $\theta_{\rm reg}(T;a)<\theta_D(T;a)$. The number $a_c(\mu)$ is finite, satisfies $a_c(\mu)>1$, and is the unique root of $\theta_{\rm reg}(T;a)=\theta_D(T;a)$.

```{=latex}
\end{theorem}
```

<!-- statement
id: thm-sep
label: PROVED
-->

```{=latex}
\begin{proof}
```

Two solutions of (2) whose angles differ at one time by a non-multiple of $\pi$ keep that property, so for $r\ge T$ the curves $\theta_D-k\pi$ are not crossed by any other solution. Suppose $\theta_{\rm reg}(T)<\theta_D(T)$. Either $\theta_{\rm reg}=\theta_D-k\pi$ with $k\ge1$, whose limit is $-\pi/2-k\pi$; or $\theta_{\rm reg}$ stays in a strip $(\theta_D-(k+1)\pi,\theta_D-k\pi)$ with $k\ge0$, and its limit from below is $-\pi/2-k\pi$. In both cases it has crossed $-\pi/2$. If $\theta_{\rm reg}(T)\ge\theta_D(T)$, then $\theta_{\rm reg}\ge\theta_D>-\pi/2$ for $r\ge T$, and there was no earlier crossing because a crossing is irreversible. This proves the first claim.

Put $f(a)=\theta_{\rm reg}(T;a)-\theta_D(T;a)$. By comparison $\theta_{\rm reg}(T;a)$ is strictly decreasing and continuous in $a$. Next, $\theta_D(T;a)$ is nondecreasing: let $a_1<a_2$ and let $y$ solve (2) for $a_2$ with $y(T)=\theta_D(T;a_1)$. By comparison $y\le\theta_D(\cdot\,;a_1)$, so $\limsup y\le-\pi/2$. If $y(T)>\theta_D(T;a_2)$ the limit of $y$ would be at least $\pi/2$. Hence $\theta_D(T;a_1)\le\theta_D(T;a_2)$. Finally $\theta_D(T;a)$ is continuous: for $a$ in a compact set there is one $r_*$ such that $u>0>v$ in (4) for $r\ge r_*$, so $\theta_D(r_*;a)=\arctan(v/u)$ is continuous, and the flow of (2) back to $T$ is continuous. So $f$ is continuous and strictly decreasing.

Let $a\le1$. Then $W\le1$ and (2) gives $\theta'\ge-(1+\sin2\theta)$. Since $-\pi/4$ is an equilibrium of the right side, $\theta_{\rm reg}\ge-\pi/4$ for all $t$. It does not cross, so $f(a)\ge0$; and $f(a)\ne0$ since $\theta_D\to-\pi/2$. Thus $f>0$ on $(0,1]$. For large $a$ we have $\theta'\le1+2r-a\,r\,\phi_\mu(r)$, and integration over $r\in[1,e]$, starting below $\pi/2$, forces a crossing, so $f(a)<0$. The unique zero of $f$ is therefore larger than 1, and by the first claim it is $a_c(\mu)$.

```{=latex}
\end{proof}
```


# Spectral meaning {#sec.spec}

Let $h_a$ be the radial operator of the channel $\kappa=-1$. Since $V$ is bounded and tends to 0, $h_a$ is self-adjoint with essential spectrum $(-\infty,-1]\cup[1,\infty)$, and an energy $E\in(-1,1)$ is an eigenvalue if and only if the regular solution decays.

```{=latex}
\begin{theorem}[threshold]\label{thm:spec}
```

Let $\mu$ have compact support. For $0<a<a_c(\mu)$ the operator $h_a$ has a lowest eigenvalue $E_1(a)$ in $(-1,1)$; it is the only eigenvalue whose upper component $u$ has no zero in $(0,\infty)$. The function $E_1$ is continuous and strictly decreasing, and $E_1(a)\to-1$ as $a\uparrow a_c(\mu)$. For $a\ge a_c(\mu)$ no eigenvalue in $(-1,1)$ has a node-free $u$.

```{=latex}
\end{theorem}
```

<!-- statement
id: thm-spec
label: PROVED
-->

```{=latex}
\begin{proof}
```

Fix $T\ge R_{\max}$ and $|E|<1$, and put $s=\sqrt{(1-E)/(1+E)}$. In (1) the bracket vanishes at $\tan\theta=\pm s$. The decaying exterior solution has $\theta\to-\arctan s$ on a suitable branch, which we call $\theta_D(t;a,E)$; every other solution has $\theta\to\arctan s$ modulo $\pi$. The barrier holds, so $\theta_D>-\pi/2$. The strip argument of Theorem \ref{thm:sep} applies: if $\theta_{\rm reg}(T)<\theta_D(T)$ the limit of $\theta_{\rm reg}$ is $\arctan s-(k+1)\pi$ or $-\arctan s-(k+1)\pi$ with $k\ge0$, which is below $-\pi/2$; otherwise $\theta_{\rm reg}\ge\theta_D>-\pi/2$. So a crossing is equivalent to $g(a,E):=\theta_{\rm reg}(T)-\theta_D(T)<0$.

The right side of (1) is decreasing in $E$ and in $a$. As before, $\theta_{\rm reg}(T)$ is strictly decreasing in each of them. Also $\theta_D(T)$ is nondecreasing in each: with the parameters raised, the solution $y$ started from the old $\theta_D(T)$ stays below the old $\theta_D$, so its limit superior is negative, while a start above the new $\theta_D(T)$ would give a limit at least $\arctan s>0$. The same argument with old energy $-1$ gives $\theta_D(T;a,-1)\le\theta_D(T;a,E)$. The decaying solution is a Whittaker function and depends continuously on $(a,E)$, so $g$ is continuous on $(0,\infty)\times(-1,1)$ and strictly decreasing in each variable.

*A zero of $g(a,\cdot)$ is the lowest eigenvalue.* Let $g(a,E_1)=0$. Then $E_1$ is an eigenvalue, $u$ has no zero, and any eigenvalue with node-free $u$ is a zero of $g(a,\cdot)$, hence equals $E_1$. If $E<E_1$ were an eigenvalue, then $g(a,E)>0$, so $\theta_{\rm reg}=\theta_D+k\pi$ with $k\ge1$ and its limit $k\pi-\arctan s$ exceeds $\pi/2$. This contradicts $\theta_{\rm reg}<\pi/2$.

*Near $E=1$.* At $E=1$ the exterior equations read, with $d/dr$, $u_r=u/r+(2+a/r)v$ and $v_r=-v/r-(a/r)u$. Their leading form $u_{rr}\approx-(2a/r)u$ is oscillatory, so $\theta_{\rm reg}\to-\infty$ and crosses $-\pi/2$ at a finite $t$. By continuity it crosses for $E$ close to 1, so $g<0$ there.

*Near $E=-1$, for $a<a_c$.* By Theorem \ref{thm:sep}, $\theta_{\rm reg}(T;a,-1)>d:=\theta_D(T;a,-1)$. Let $L=\lim_{E\downarrow-1}\theta_D(T;a,E)$, which exists by monotonicity, and suppose $L>d$. Let $y$ solve (2) with $y(T)=(L+d)/2$. Since $y(T)>d$, the limit of $y$ is at least $\pi/2$, so $y>0$ at some $r_*>a$. For $E$ close to $-1$, the solution $y_E$ of (1) from the same initial value satisfies $y_E(r_*)>0$ by continuity and $y_E<\theta_D(\cdot\,;a,E)$, because $\theta_D(T;a,E)\ge L$. So $\theta_D>0$ at $r_*$. But at $\theta=0$ equation (1) gives $\theta'=-a+r(1-E)>0$ when $r\ge r_*$ and $E<0$, so $\theta_D$ stays positive, which contradicts its limit $-\arctan s$. Hence $L\le d$, and $g(a,E)>0$ for $E$ close to $-1$.

So $g(a,\cdot)$ has a zero $E_1(a)$ for $a<a_c$. Since $g$ is continuous and strictly decreasing in both variables, $E_1$ is continuous and strictly decreasing.

*For $a\ge a_c$.* For every $E\in(-1,1)$,
$$\theta_{\rm reg}(T;a,E)<\theta_{\rm reg}(T;a,-1)\le\theta_D(T;a,-1)\le\theta_D(T;a,E),$$
so $g(a,E)<0$ and no eigenvalue has a node-free $u$. Finally let $E_*=\lim_{a\uparrow a_c}E_1(a)$. If $E_*>-1$, continuity gives $g(a_c,E_*)=0$, which was just excluded. So $E_*=-1$.

```{=latex}
\end{proof}
```


The theorem concerns the channel $\kappa=-1$ only. We make no claim about the order in which the channels become critical.

# Comparison theorems {#sec.comp}

```{=latex}
\begin{theorem}[monotonicity]\label{thm:mono}
```

Let $\mu_1,\mu_2$ have compact support.

(i) If $\phi_{\mu_1}\ge\phi_{\mu_2}$ and $\mu_1\ne\mu_2$, then $a_c(\mu_1)<a_c(\mu_2)$.

(ii) $a_c(\delta_S)$ is strictly increasing in $S>0$.

(iii) If $\mu^\lambda$ is the image of $\mu$ under $r\mapsto\lambda r$ with $\lambda>1$, then $a_c(\mu^\lambda)>a_c(\mu)$.

```{=latex}
\end{theorem}
```

<!-- statement
id: thm-mono
label: PROVED
-->

```{=latex}
\begin{proof}
```

(i) Take $T$ beyond both supports and $a=a_c(\mu_2)$. The potential determines the charge law, so $\phi_{\mu_1}\not\equiv\phi_{\mu_2}$, and both equal $1/r$ beyond $T$. By strict comparison $\theta_{\mu_1}(T)<\theta_{\mu_2}(T)=\theta_D(T)$. So $f(a)<0$ for $\mu_1$, and $a>a_c(\mu_1)$. (ii) $1/\max(r,S)$ decreases with $S$. (iii) $\phi_{\mu^\lambda}(r)=\int d\mu(s)/\max(r,\lambda s)\le\phi_\mu(r)$, and the values at $r=0$ differ.

```{=latex}
\end{proof}
```


```{=latex}
\begin{theorem}[two shells]\label{thm:sand}
```

Let $S_h=\langle1/r\rangle^{-1}$ be the harmonic-mean radius of $\mu$. Then
$$a_c(\delta_{S_h})\le a_c(\mu)\le a_c(\delta_{R_{\max}}),$$
with strict inequalities unless $\mu$ is a shell.

```{=latex}
\end{theorem}
```

<!-- statement
id: thm-sand
label: PROVED
-->

```{=latex}
\begin{proof}
```

For $s\le R_{\max}$ we have $1/\max(r,s)\ge1/\max(r,R_{\max})$, so $\phi_\mu\ge\phi_{\delta_{R_{\max}}}$. Also $\phi_\mu(r)\le1/r$ and $\phi_\mu(r)\le\phi_\mu(0)=1/S_h$, so $\phi_\mu\le\phi_{\delta_{S_h}}$. Apply Theorem \ref{thm:mono}(i).

```{=latex}
\end{proof}
```


For the ball, $S_h=2B/3$. By Jensen's inequality $S_h\le\langle r\rangle\le R_{\rm rms}\le R_{\max}$, so Theorem \ref{thm:sand} does not decide the comparison between $\mu$ and the shell of the same root-mean-square radius. In that comparison neither potential dominates the other, and a different argument is needed; it is given in Section [6](#sec.rms).

Part (iii) of Theorem \ref{thm:mono} has a practical use. For a fixed shape, the critical charge at any radius between two tabulated radii lies between the two tabulated values.

# The shell {#sec.shell}

```{=latex}
\begin{theorem}[shell equation]\label{thm:shell}
```

Let $0<S<1/2$, and for $a>1$ put
$$w=\sqrt{a^2-2aS},\qquad x=\sqrt{8aS},\qquad \nu=\sqrt{a^2-1}.$$
If $1<a<\pi$, $K_{2i\nu}>0$ on $[x,\infty)$ and
$$w\cot w=\frac{(x/2)\,K_{2i\nu}'(x)}{K_{2i\nu}(x)}, \tag{5}$$
then $a=a_c(\delta_S)$. Conversely, if $a_c(\delta_S)<\pi$, then $a=a_c(\delta_S)$ has all these properties.

```{=latex}
\end{theorem}
```

<!-- statement
id: thm-shell
label: PROVED
-->

```{=latex}
\begin{proof}
```

For $r\le S$ the potential is the constant $-v_0$, $v_0=a/S>2$. With $p=\sqrt{v_0(v_0-2)}$ the regular solution at $E=-1$ is $u=\sin(pr)/p$ and $v=(u_r-u/r)/v_0$, and $pS=w$. So at $r=S$ we have $a\tan\theta_{\rm reg}=w\cot w-1$. By (4), $a\tan\theta_D=(x/2)K'/K-1$. Hence (5) says that the two angles agree modulo $\pi$. If $a<\pi$ then $w<\pi$, so $u>0$ on $(0,S]$ and $\theta_{\rm reg}(S)\in(-\pi/2,\pi/2)$. If $K_{2i\nu}>0$ on $[x,\infty)$, then $\theta_D\in(-\pi/2,\pi/2)$ for $r\ge S$. The angles then agree, and Theorem \ref{thm:sep} gives $a=a_c$. Conversely, at $a=a_c>1$ the angles agree at $S$ and $\theta_D>-\pi/2$ for $r\ge S$. Also $\theta_{\rm reg}=\theta_D$ there, and $\theta_{\rm reg}<\pi/2$. So $K_{2i\nu}>0$ on $[x,\infty)$, and (5) holds.

```{=latex}
\end{proof}
```


The equation itself is not new: closed equations of this type for cut-off Coulomb potentials are in [ZP72; KMNFLP15], and for the shell it is equation (11) of [DRT08], up to notation. The node condition matters in computation, since (5) has further roots. It is a finite check, because $K_{im}$ with $m>0$ has no zero in $[m,\infty)$ [Dun90].

```{=latex}
\begin{theorem}[small shells]\label{thm:small}
```

As $S\to0$, with $L=\ln\frac1{2S}-2\gamma_E$, where $\gamma_E$ is Euler's constant,
$$\sqrt{a_c(\delta_S)^2-1}=\frac{\pi}{L+\tan1}+O(L^{-4}),\qquad a_c(\delta_S)=1+\frac{\pi^2}{2(L+\tan1)^2}+O(L^{-4}).$$

```{=latex}
\end{theorem}
```

<!-- statement
id: thm-small
label: PROVED
-->

```{=latex}
\begin{proof}
```

By Theorem \ref{thm:mono}, $a_c(\delta_S)$ decreases to a limit $a_0\ge1$ as $S\downarrow0$. Suppose $a_0>1$. For $r\ge S$ and $a=a_c(\delta_S)\geq a_0$, (2) gives $\theta'\le1+2r-a_0\le-(a_0-1)/2$ as long as $r\le r_0=(a_0-1)/4$. So the angle falls by at least $\frac12(a_0-1)\ln(r_0/S)$, which is unbounded as $S\to0$, and $\theta_{\rm reg}$ crosses $-\pi/2$. This is impossible at $a=a_c$. So $a_c\to1$ and $\nu\to0$.

Put $x^2=8aS$ and $\Phi=\nu\ln\frac1{2aS}+\arg\Gamma(1+2i\nu)$. Since $\arg\Gamma(1+2i\nu)=-2\gamma_E\nu+O(\nu^3)$, we have $0<\Phi=O(\nu L)$ for small $S$. In the power series of $K_{2i\nu}$ at 0 the term of order $x^{2k}$ carries the factor $\sin(\Phi+\delta_k)$ with $\delta_k=O_k(\nu)$, and $|\sin(\Phi+\delta_k)|\le\Phi+|\delta_k|$. Hence
$$K_{2i\nu}(x)=C_\nu\big(\sin\Phi+O(x^2\nu L)\big),\qquad \tfrac x2K_{2i\nu}'(x)=-\nu\,C_\nu\big(\cos\Phi+O(x^2L)\big),$$
with $C_\nu>0$. The node condition bounds $\Phi$ as follows. For $r\ge S$ put $\Phi(r)=\nu\ln\frac1{2ar}+\arg\Gamma(1+2i\nu)$, which is continuous and decreasing, with $\Phi(S)=\Phi$. If $\Phi>\pi$, choose $r_1\ge S$ with $\Phi(r_1)=\min(\Phi,\frac{3\pi}2)$. Then $8ar_1=O(e^{-\pi/\nu})$, and the first expansion, used at $r_1$ in place of $S$, reads $K_{2i\nu}(\sqrt{8ar_1})=C_\nu(\sin\Phi(r_1)+O(e^{-\pi/\nu}))$. The left side is positive, so $\sin\Phi(r_1)\ge-O(e^{-\pi/\nu})$. Since $\Phi(r_1)\in(\pi,\frac{3\pi}2]$, this forces $\Phi(r_1)\le\pi+O(e^{-\pi/\nu})<\frac{3\pi}2$ for small $\nu$, hence $r_1=S$. In all cases $\Phi\le\pi+O(e^{-\pi/\nu})$. So $\nu=O(1/L)$, while $x^2$ is exponentially small in $L$. As $S\to0$ the left side of (5) tends to $\cot1>0$. Multiplying (5) by $K_{2i\nu}(x)/(\nu C_\nu)$ gives
$$(\cot1+o(1))\Big(\frac{\sin\Phi}{\nu}+O(x^2L)\Big)=-\cos\Phi+O(x^2L).$$
So $\sin\Phi=O(\nu)$, and $\Phi$ can only accumulate at $0$ and $\pi$. Near $0$ the right side would tend to $-1$ while the left side is at least $-o(1)$, which is impossible. Hence $\Phi\to\pi$. More precisely $w=1+O(\nu^2)$, so the left side of (5) is $\cot1+O(\nu^2)$, and we get $\tan(\pi-\Phi)=\nu\tan1+O(\nu^3)$, that is, $\Phi=\pi-\nu\tan1+O(\nu^3)$. Since $\ln a=O(\nu^2)$, also
$$\Phi=\nu L-\nu\ln a+O(\nu^3)=\nu L+O(\nu^3).$$
Therefore $\nu(L+\tan1)=\pi+O(\nu^3)$, which is the first formula, and the second follows from $a_c=\sqrt{1+\nu^2}$.

```{=latex}
\end{proof}
```


The law explains the slow variation with the nuclear size, but it is not a numerical substitute for (5) at nuclear radii. Together with Theorem \ref{thm:sand} it gives $a_c-1\sim\pi^2/(2\ln^2(1/R))$ for any fixed shape scaled to radius $R\to0$. This leading behaviour is classical [ZP72; RVX10, equation (393)]; the theorem adds a proof, the constant $\tan1$ for the shell, and the size of the error.

# Fixed root-mean-square radius {#sec.rms}

Scattering and spectroscopy determine mainly the root-mean-square charge radius, so we compare charge laws at fixed $R=R_{\rm rms}$. Throughout this section $E=-1$.

## A convexity criterion {#sec.convexity}

For $\varepsilon\in[0,1]$ let $\mu_\varepsilon=(1-\varepsilon)\delta_R+\varepsilon\mu$, let $\theta_\varepsilon$ be the regular angle for $\mu_\varepsilon$ and $N_\varepsilon$ the corresponding $N$.

```{=latex}
\begin{lemma}[convexity criterion]\label{lem:conv}
```

Let $\mu\ne\delta_R$ have root-mean-square radius $R$, let $T\ge R_{\max}(\mu)$, and let $a>0$. If for every $\varepsilon\in[0,1]$ the function $N_\varepsilon/r^2$ is strictly decreasing on $(0,T)$, then $\theta_\mu(T;a)<\theta_{\delta_R}(T;a)$.

```{=latex}
\end{lemma}
```

<!-- statement
id: lem-conv
label: PROVED
-->

```{=latex}
\begin{proof}
```

By (2) and (3) the derivative of the right side of (2) with respect to $\theta$ is $-(\ln N)'$, so $N$ is an integrating factor for the linearised equation. Since $N=O(r^2)$ at the origin,
$$\frac{d\theta_\varepsilon(T)}{d\varepsilon}=-\frac1{N_\varepsilon(T)}\int_0^TN_\varepsilon(r)\,a\,\big(\phi_\mu(r)-\phi_{\delta_R}(r)\big)\,dr=-\frac a{N_\varepsilon(T)}\Big[\int H\,d\mu-H(R)\Big],\qquad H(s)=\int_0^T\frac{N_\varepsilon(r)}{\max(r,s)}\,dr .$$
With $M(s)=\int_0^sN_\varepsilon\,dr$ we have $H'(s)=-M(s)/s^2$ (derivative in $s$). Put $h(q)=H(\sqrt q)$. Then $h'(q)=-M(s)/(2s^3)$ at $s=\sqrt q$, and
$$\frac d{ds}\frac{M(s)}{s^3}=\frac{s\,N_\varepsilon(s)-3M(s)}{s^4}<0,$$
because $M(s)=\int_0^s(N_\varepsilon/r^2)\,r^2dr>\frac{N_\varepsilon(s)}{s^2}\cdot\frac{s^3}3$. So $h$ is strictly convex on $[0,T^2]$. Since $\int s^2d\mu=R^2$ and $\mu$ is not a shell, Jensen's inequality gives $\int H\,d\mu=\int h(s^2)\,d\mu(s)>h(R^2)=H(R)$. Hence $d\theta_\varepsilon(T)/d\varepsilon<0$ for all $\varepsilon$.

```{=latex}
\end{proof}
```


At $a=a_c(\delta_R)$ we have $\theta_{\delta_R}(T)=\theta_D(T)$. So under the hypothesis of the lemma at this coupling, Theorem \ref{thm:sep} gives $a_c(\mu)<a_c(\delta_R)$. By (3), the hypothesis holds when
$$\sin\theta_\varepsilon\,(r\cos\theta_\varepsilon-\sin\theta_\varepsilon)<0\quad\text{on }(0,T). \tag{6}$$

## Every shape, at small radius {#sec.small}

```{=latex}
\begin{theorem}[small radius]\label{thm:smallR}
```

Let $\mu$ have compact support and root-mean-square radius 1, $\mu\ne\delta_1$, and let $\mu^R$ be its dilation to root-mean-square radius $R$. There is $R_0(\mu)>0$ such that $a_c(\mu^R)<a_c(\delta_R)$ for all $0<R<R_0(\mu)$.

```{=latex}
\end{theorem}
```

<!-- statement
id: thm-smallR
label: PROVED
-->

```{=latex}
\begin{proof}
```

Write $r=R\varrho$ and let $T$ bound the support of $\mu$. In the variable $\varrho$ the angle for $\mu^R$ solves
$$\theta'=-\sin2\theta+2R\varrho\cos^2\theta-a\,\varrho\,\phi_\mu(\varrho).$$
This makes sense for $R=0$, the massless equation. There $(\ln N/\varrho^2)'=-4\sin^2\theta$, which is negative except at isolated points, because $\theta'=-W<0$ where $\sin\theta=0$. The proof of Lemma \ref{lem:conv} applies without change and gives $\theta_\mu(T)<\theta_{\delta_1}(T)$ at $R=0$, $a=1$. Both sides are continuous in $(R,a)$, so the inequality persists for $(R,a)$ close to $(0,1)$. By Theorem \ref{thm:small}, $a_c(\delta_R)\to1$ as $R\to0$. So for small $R$ the inequality holds at $a=a_c(\delta_R)$, where the right side is $\theta_D$, and Theorem \ref{thm:sep} gives $a_c(\mu^R)<a_c(\delta_R)$.

```{=latex}
\end{proof}
```


## Explicit constants {#sec.constants}

For $1<\bar a<\pi$ and $0<\bar T<1/2$ put $\bar\nu=\sqrt{\bar a^2-1}$ and
$$\Lambda_0(\bar a,\bar T)=\exp\Big\{\frac1{\bar\nu}\Big[\pi+\arctan\frac{\bar a\cot\bar a}{\bar\nu}-\arctan\frac{\bar a\bar T+1}{\bar\nu}\Big]\Big\}. \tag{7}$$

```{=latex}
\begin{theorem}[shell maximality under a ratio condition]\label{thm:W}
```

Let $\mu\ne\delta_R$ have root-mean-square radius $R$, harmonic-mean radius $S_h$ and outer radius $R_{\max}\le\bar T$. If
$$a_c(\delta_R)\le\bar a\qquad\text{and}\qquad \frac{R_{\max}}{S_h}<\Lambda_0(\bar a,\bar T),$$
then $a_c(\mu)<a_c(\delta_R)$.

```{=latex}
\end{theorem}
```

<!-- statement
id: thm-W
label: PROVED
-->

```{=latex}
\begin{proof}
```

Let $a=a_c(\delta_R)\in(1,\bar a]$ and $T=R_{\max}$. We show that every $\theta=\theta_\varepsilon$ satisfies
$$-\pi+\arctan\bar T<\theta<0\quad\text{on }(0,T]. \tag{8}$$

*Upper bound.* For $r\le T$, $a\phi_{\mu_\varepsilon}(r)\ge a/T>2$. So $\theta<0$ near the origin, and at $\theta=0$ equation (2) gives $\theta'=r(2-a\phi_{\mu_\varepsilon})<0$.

*Lower bound.* Since $S_h\le R$, the harmonic-mean radius of $\mu_\varepsilon$ is at least $S_h$, so $\phi_{\mu_\varepsilon}\le\phi_{\delta_{S_h}}$ as in Theorem \ref{thm:sand}. By comparison $\theta\ge\theta^{\rm sh}$, the angle of the shell $\delta_{S_h}$ at the same $a$. For $r\le S_h$, with $v_0=a/S_h$, $y=pr$ and $w=\sqrt{a^2-2aS_h}$ as in Theorem \ref{thm:shell}, $\tan\theta^{\rm sh}=(y\cot y-1)/(v_0r)$. As $(1-y\cot y)/y$ is increasing on $(0,\pi)$, this decreases in $r$; at $r=S_h$ it equals $(w\cot w-1)/a\ge\cot a-1/a$, because $w<a$ and $w\cot w$ is decreasing on $(0,\pi)$. Finally $\cot a-1/a$ is decreasing in $a$ on $(0,\pi)$. So
$$\theta\ge\theta_s:=\arctan(\cot\bar a-1/\bar a)\quad\text{on }(0,S_h].$$
For $r\ge S_h$, (2) and $W\le\bar a$ give $\theta'\ge-(\bar a+\sin2\theta)$. The solution of $\vartheta'=-(\bar a+\sin2\vartheta)$ that starts at $\theta_s$ needs the time
$$\tau_*=\int_{-\pi+\arctan\bar T}^{\theta_s}\frac{d\vartheta}{\bar a+\sin2\vartheta}=\ln\Lambda_0(\bar a,\bar T)$$
to reach $-\pi+\arctan\bar T$, since $\bar\nu^{-1}\arctan((\bar a\tan\vartheta+1)/\bar\nu)$ is a primitive on each branch. The available time is $\ln(T/S_h)<\tau_*$. This proves (8).

*Conclusion.* For $-\pi/2\le\theta<0$ we have $\sin\theta<0$ and $r\cos\theta-\sin\theta>0$. For $\theta=-\pi+\beta$ with $\arctan\bar T<\beta<\pi/2$ we have $\sin\theta<0$ and $r\cos\theta-\sin\theta=\cos\beta\,(\tan\beta-r)>0$, since $r\le\bar T$. So (6) holds, Lemma \ref{lem:conv} applies, and $a_c(\mu)<a_c(\delta_R)$.

```{=latex}
\end{proof}
```


Table 1 lists usable constants for $\bar T=0.1$, that is $R_{\max}\le38.6$ fm. The numerical inputs, namely the bounds on $a_c(\delta_R)$ at 7, 12 and 20 fm and the values of $\Lambda_0$, are certified in Section [7](#sec.cert); Theorem \ref{thm:mono}(ii) extends each bound to all smaller $R$.

| $\bar a$ | valid for $R\le$ | $\theta_s$ | $\tau_*$ | $\Lambda_0(\bar a,0.1)$ |
|---:|---:|---:|---:|---:|
| 1.50 | 20 fm | $-0.53728$ | 2.17968 | 8.8434 |
| 1.37 | 20 fm | $-0.48453$ | 2.72223 | 15.2142 |
| 1.30 | 12 fm | $-0.45691$ | 3.14755 | 23.2791 |
| 1.25 | 7 fm | $-0.43749$ | 3.55272 | 34.9084 |

: Constants of Theorem \ref{thm:W} for $\bar T=0.1$, truncated towards zero.

The first application of these constants compares the two charge laws that are used most often.

```{=latex}
\begin{corollary}[ball against shell]\label{cor:ball}
```

For every $0<R\le20$ fm, the uniform ball of root-mean-square radius $R$ has a strictly smaller critical charge than the uniform shell of the same root-mean-square radius.

```{=latex}
\end{corollary}
```

<!-- statement
id: cor-ball
label: PROVED
-->

```{=latex}
\begin{proof}
```

For the ball $R_{\max}/S_h=3/2<8.84$, and $R_{\max}=\sqrt{5/3}\,R\le25.9$ fm $<0.1\,\lambda_C$.

```{=latex}
\end{proof}
```


The ratio condition is not satisfied by every charge law with bounded support, since $S_h$ can be made arbitrarily small by placing a little charge close to the centre. We do not know whether the condition is needed.

```{=latex}
\begin{conjecture}[shell maximality]\label{conj:S}
```

Let $R>0$. Among all spherical charge laws of Section [2](#sec.sep) (compact support, $\langle1/r\rangle<\infty$) with root-mean-square radius $R$, the uniform shell $\delta_R$ has the largest critical coupling.

```{=latex}
\end{conjecture}
```

<!-- statement
id: conj-S
label: CONJECTURE
-->

Theorems \ref{thm:smallR} and \ref{thm:W} prove the inequality in two regimes. The following evidence is floating-point and not certified. We computed $a_c$ for 949 mixtures of two shells at fixed root-mean-square radius, with $R$ between 0.001 and 10 in units of $\lambda_C$, and found none above the shell (seven values of $R$, outer shell radius at most $30\lambda_C$; program `code/two_shells.py`, output `results/two_shells.txt`). Two laws of unbounded support, which lie outside the class of the conjecture and were cut off where the remaining charge is negligible, also agree with it: at $R=7$ fm the Fermi law with 90 to 10 percent surface thickness 2.3 fm gives $Z_{\rm crit}\approx169.70$ and the Gaussian law gives $169.43$, against $169.86$ for the shell and $169.73$ for the ball.

# Certified values {#sec.cert}

## What is certified {#sec.certified}

We take $\alpha^{-1}=137.035999084$ and $\lambda_C=386.15926796$ fm (the CODATA 2018 recommended values) as exact decimals. The enclosures below are statements about the mathematical problem with these inputs. Changing the inputs within their experimental uncertainty changes $Z_{\rm crit}$ far above the 40th decimal, and the model omits effects that are much larger still, such as electron screening. The width of the intervals is therefore a property of the proof, not a claim of physical accuracy. $Z$ is treated as a real parameter.

```{=latex}
\begin{theorem}[certified enclosures]\label{thm:cert}
```

For the uniform shell and the uniform ball at each of the ten root-mean-square radii of Table 2, $Z_{\rm crit}$ lies in an interval of width at most $10^{-40}$ whose two ends share all the digits printed in the table.

```{=latex}
\end{theorem}
```

<!-- statement
id: thm-cert
label: PROVED
certificate: results/cert_O2.txt
-->

```{=latex}
\begin{proof}
```

This is a computer-assisted proof. For each of the twenty cases the program `code/cert_wp18_dirac.c` carries out the three checks of Section [7.2](#sec.method) in the outward rounded arithmetic of Section [7.3](#sec.arithmetic). The first check and Theorem \ref{thm:sep} place $a_c$ in a bracket of width $2^{-150}$, so $Z_{\rm crit}=a_c/\alpha$ lies in an interval of width less than $10^{-40}$. The intervals and the outcome of every check are recorded in `results/cert_O2.txt`, and the digits of Table 2 are those shared by the two ends.

```{=latex}
\end{proof}
```

The full intervals, with 40 decimals, are in `results/cert_O2.txt`. Theorem \ref{thm:mono}(iii) turns the table into bounds for all intermediate radii. For example, for every $R$ between 7 and 8.5 fm, $Z_{\rm crit}$ lies between 169.860 and 172.363 for the shell, and between 169.733 and 172.218 for the ball.

Figure 1 shows the certified values: the two critical charges are close on the scale of their growth with the radius, and their difference increases with the radius over the ten points.

```{=latex}
\floatplacement{figure}{H}
```

![Certified critical charges of the uniform shell and the uniform ball at equal root-mean-square radius (top), and their difference (bottom). The lines only join the ten certified points.](figures/shell_ball.png){width=80%}

<!-- audio-description
Two stacked plots against the root-mean-square radius from 0.5 to 20 femtometres. The top plot shows the critical charges of the shell and of the ball, which both rise from about 151 to about 187 and nearly coincide. The bottom plot shows shell minus ball, which is positive and increases from about 0.03 to about 0.27.
-->

The numbers behind the figure are listed in Table 2.

\begingroup\footnotesize\setlength{\tabcolsep}{3pt}

| $R_{\rm rms}$ (fm) | shell | ball | shell minus ball |
|---:|---:|---:|---:|
| 0.5 | 151.3557081787301599 | 151.3237456255836247 | 0.0319625531465352 |
| 1.0 | 154.3898929027351064 | 154.3462624354097500 | 0.0436304673253564 |
| 2.0 | 158.4187934835621196 | 158.3572619552099004 | 0.0615315283522192 |
| 4.0 | 163.8964280604362262 | 163.8061234894379240 | 0.0903045709983022 |
| 7.0 | 169.8609114387093756 | 169.7333642554706264 | 0.1275471832387492 |
| 8.5 | 172.3622556332384539 | 172.2172214128999816 | 0.1450342203384722 |
| 10.0 | 174.6644060133606516 | 174.5022872252378355 | 0.1621187881228161 |
| 12.0 | 177.5026840509171697 | 177.3181824104133050 | 0.1845016405038647 |
| 15.0 | 181.3970153784579997 | 181.1794039737820467 | 0.2176114046759529 |
| 20.0 | 187.2268581469002444 | 186.9544169722973800 | 0.2724411746028643 |

: Critical charges $Z_{\rm crit}$ for shell and ball at equal $R_{\rm rms}$, truncated to 16 decimals, and their difference.

\endgroup

The same enclosures, expressed through the coupling $a_c$ that the proofs work with, are given in Table 3.

| $R_{\rm rms}$ (fm) | shell | ball |
|---:|---:|---:|
| 0.5 | 1.10449596595382574472 | 1.10426272393450100602 |
| 1.0 | 1.12663748164522490187 | 1.12631909474238915901 |
| 2.0 | 1.15603778965011190481 | 1.15558877239359887894 |
| 4.0 | 1.19601002040326195269 | 1.19535103611006942042 |
| 7.0 | 1.23953495850815404466 | 1.23860420174284184620 |
| 8.5 | 1.25778814899276393381 | 1.25672978315234291031 |
| 10.0 | 1.27458775198402633247 | 1.27340471402898912367 |
| 12.0 | 1.29529966751373117409 | 1.29395329399336322066 |
| 15.0 | 1.32371797623240364543 | 1.32212998908938612293 |
| 20.0 | 1.36626039433721624696 | 1.36427229503174933794 |

: Critical couplings $a_c=Z_{\rm crit}\,\alpha$, truncated to 20 decimals.

The next two subsections describe how these enclosures are obtained and what has to be trusted.

## Proof method {#sec.method}

For the shell the program evaluates the difference of the two sides of (5). For the ball the interior solution at $E=-1$ is a power series: with $V=v_0+v_2r^2$, $v_0=-3a/(2B)$, $v_2=a/(2B^3)$, $u=\sum U_nr^n$ and $v=\sum W_nr^n$,
$$(n-1)U_n=-v_0W_{n-1}-v_2W_{n-3},\qquad(n+1)W_n=(2+v_0)U_{n-1}+v_2U_{n-3},\qquad U_1=1,\ W_0=0,$$
and $1+a\,v(B)/u(B)$ replaces $w\cot w$. For each radius the program does the following.

1. It evaluates the matching function in interval arithmetic at the two ends of a bracket of width $2^{-150}$ in $a$ and proves that the signs are opposite. The sign at one end, together with the node checks, says that $\theta_{\rm reg}>\theta_D$; at the other end it says $\theta_{\rm reg}<\theta_D$. By Theorem \ref{thm:sep} the bracket contains $a_c$.
2. It proves the node condition for $K_{2i\nu}$: positivity on $[x,2\nu]$ by subdivision into 32 to 34 pieces, and beyond $2\nu$ by convexity in $\ln x$, since $(x\,d/dx)^2K_{2i\nu}=(x^2-4\nu^2)K_{2i\nu}$.
3. It proves by subdivision that the interior $u$ is positive up to the nuclear radius.

$K_{2i\nu}$ and its derivative are computed from the ascending series divided by $|\Gamma(2i\nu)|$, with 60 terms and a geometric tail bound. The argument of the Gamma function is computed by a shift of 40 and Stirling's series with 24 terms and an explicit remainder. The ball series uses order 160 with an explicit tail bound. The search for the bracket is not part of the proof; only the final sign checks are.

The program also evaluates (7) and proves the inequalities $a_c(\delta_R)\le\bar a$ behind Table 1, as well as the strict positivity of the ten differences in Table 2, which confirms Corollary \ref{cor:ball} independently at these radii.

## Arithmetic {#sec.arithmetic}

The program is one C file. All numbers are 512-bit integers interpreted as fixed-point numbers with 256 fractional bits, and every operation rounds outwards. No floating-point number is used, so the result does not depend on the rounding mode, on the mathematical library or on contraction of operations. What must be trusted is the C source, the compiler and the processor.

## Lean {#sec.lean}

The directory `lean/` contains a Lean 4 development without external libraries, with 11 theorems, no `sorry`, and only the standard axioms `propext`, `Classical.choice` and `Quot.sound`. Nine of them are algebraic identities: the amplitude and angle equations (2) and (3), the integrating factor in the proof of Lemma \ref{lem:conv}, the Wronskian identity, the derivative of $N/r^2$ in (3) with and without the mass term, the conserved quantity of the exterior equation without mass, and two identities for that massless system at $a=1$. The other two are elementary integer inequalities that model the order step in the proof of Lemma \ref{lem:conv} and the monotonicity of the maximum in the shell potential. It does not formalise existence or comparison for differential equations, properties of Bessel functions, or the numerical enclosures. Those rest on the proofs above and on the program.

## Comparison with the literature {#sec.literature}

The figure usually quoted for the critical charge is about 172 or 173. It is not the quantity in Table 2. Soff, Müller and Rafelski [SMR74] give $173\pm2$ after estimating electron-electron interaction, vacuum polarisation, self-energy and other corrections, and [RKMRG16] gives about $171.5$ with a screened atomic potential. Table 2 is for one electron in the field of the bare nucleus, where the critical charge is lower at the same radius.

For bare nuclei the values are consistent with earlier ones as far as we could check.

- Take a uniform ball of outer radius $1.2\,A^{1/3}$ fm. Solving for $Z$ self-consistently (floating point, not certified) gives $Z_{\rm crit}\approx169.7$ for $A=2.5Z$, and $170.4$ for the mass formula $A=0.00733Z^2+1.3Z+63.6$. For the second model [SMR74] quotes the result of Pieper and Greiner [PG69] as about 169. We have not traced the difference of about one unit.
- [RKMRG16] quotes $Z_{\rm crit}\,\alpha=1.27459$ for a nuclear radius of 10 fm, without stating the charge model in that passage. Our shell value at 10 fm is $1.274587\ldots$
- [DRT08] tabulates $a_c$ against $\sqrt{2R}$, with $R$ the outer radius in units of $\lambda_C$. At $\sqrt{2R}=0.25$, that is $R\approx12.07$ fm, it has 1.296 for the shell and 1.267 for the ball; our floating-point values are 1.29597 and 1.26630. At $\sqrt{2R}=0.10$, that is $R\approx1.93$ fm, it has 1.154 for the shell, and we find 1.15432. For the ball it has 1.121 there, and we find 1.14226. The entry 1.121 is excluded by our results: the harmonic-mean radius of this ball is $2R/3\approx1.287$ fm, so by Theorems \ref{thm:sand} and \ref{thm:mono}(ii) its critical coupling exceeds that of the shell of radius 1 fm, which is $1.1266\ldots$ by Theorem \ref{thm:cert}.

The comparison at equal root-mean-square radius uses outer radius $R$ for the shell and $\sqrt{5/3}\,R$ for the ball. This is the natural convention, since the root-mean-square radius is what electron scattering measures, but it is a convention. At equal outer radius the shell is again above the ball, for every $R$, by Theorem \ref{thm:sand}, and the gap is larger, by Theorem \ref{thm:mono}(iii).

# Concluding remarks {#sec.end}

For compactly supported charge laws, the Prüfer angle at the edge of the lower continuum gives a complete elementary description of the critical charge of the $1s_{1/2}$ channel: a matching condition with a unique root, its spectral meaning, and comparison between nuclei. The comparison at fixed root-mean-square radius rests on one convexity property, which holds as long as the angle has not wound too far inside the nucleus. This is why the results of Section [6](#sec.rms) need either a small radius or a ratio condition, and why they stop short of Conjecture \ref{conj:S}.

# Code and data {#sec.code .unnumbered}

The code and data are archived at https://github.com/mik-tf/dirac-coulomb-finite-nucleus-zcrit (DOI: 10.5281/zenodo.25571369). The repository contains:

- `code/cert_wp18_dirac.c`: the certifying program; `code/run_cert.sh`: build, audit and run;
- `results/cert_O0.txt`, `results/cert_O2.txt`: its output at the two optimisation levels; `results/binary_audit.txt`; `results/SHA256SUMS`; `code/build_record.txt`: the record that the two builds agree;
- `code/crosscheck_mpmath.py`: a floating-point check, using the Bessel function of mpmath, that the matching function changes sign across each certified interval for $a_c$; `results/crosscheck_mpmath.txt`: its output;
- `lean/`: the Lean development; `results/lean_audit.txt`: the output of its axiom check;
- `code/two_shells.py`: the floating-point computation on 949 mixtures of two shells; `results/two_shells.txt`: its output;
- `figures/shell_ball.py`: the program that draws Figure 1.

We compiled the certifying program with gcc 13.3.0 at `-O0` and at `-O2`; the two outputs are byte-identical. The binaries link only to the C library, and their disassembly contains no fused multiply-add, no hardware square root, no x87 instruction and no SSE or AVX floating-point arithmetic (`results/binary_audit.txt`).

To reproduce, on Linux with gcc, Lean 4.36.0 and, for the two floating-point programs, Python 3 with NumPy and mpmath:

```
bash code/run_cert.sh
cd lean && lake build && lake env lean DiracZcrit/Axioms.lean
cd .. && python3 code/two_shells.py > results/two_shells.txt
python3 code/crosscheck_mpmath.py \
  > results/crosscheck_mpmath.txt
```

The script `code/run_cert.sh` should end with `ALL CHECKS PASSED` after about two minutes for both builds.

# Use of AI {#sec.ai .unnumbered}

Claude (Anthropic) and Gemini (Google) were used in December 2026, under the author's direction, for exploratory computation, derivations, code, checks, figures, literature search and drafting.

# References {#sec.references .unnumbered}

- **[AQ26]** H. Ammari, J. Qiu, *The concentration conjecture for Dirac-Coulomb operators*, arXiv:2610.28193 (2026).
- **[DES00]** J. Dolbeault, M. J. Esteban, E. Séré, *On the eigenvalues of operators with gaps. Application to Dirac operators*, J. Funct. Anal. **174** (2000), 208-226, doi:10.1006/jfan.1999.3542.
- **[DRT08]** D. A. Dicus, W. W. Repko, V. L. Teplitz, *Critical charges on strange quark nuggets and other extended objects*, Phys. Rev. D **78** (2008), 094006, doi:10.1103/PhysRevD.78.094006, arXiv:0808.1739.
- **[Dun90]** T. M. Dunster, *Bessel functions of purely imaginary order, with an application to second-order linear differential equations having a large parameter*, SIAM J. Math. Anal. **21** (1990), 995-1018, doi:10.1137/0521055.
- **[EL07]** M. J. Esteban, M. Loss, *Self-adjointness for Dirac operators via Hardy-Dirac inequalities*, J. Math. Phys. **48** (2007), 112107, doi:10.1063/1.2811950.
- **[ELS21a]** M. J. Esteban, M. Lewin, E. Séré, *Dirac-Coulomb operators with general charge distribution I. Distinguished extension and min-max formulas*, Ann. H. Lebesgue **4** (2021), 1421-1456, doi:10.5802/ahl.106.
- **[ELS21b]** M. J. Esteban, M. Lewin, E. Séré, *Dirac-Coulomb operators with general charge distribution II. The lowest eigenvalue*, Proc. London Math. Soc. **123** (2021), 345-383, doi:10.1112/plms.12396, arXiv:2003.04051.
- **[ELS22]** M. J. Esteban, M. Lewin, E. Séré, *Which nuclear shape generates the strongest attraction on a relativistic electron? An open problem in relativistic quantum mechanics*, in: Mathematics Going Forward, Lecture Notes in Mathematics, Springer, 487-497, doi:10.1007/978-3-031-12244-6_34, arXiv:2203.13484.
- **[Kla80]** M. Klaus, *Dirac operators with several Coulomb singularities*, Helv. Phys. Acta **53** (1980), 463-482.
- **[Kla85]** M. Klaus, *On coupling constant thresholds and related eigenvalue properties of Dirac operators*, J. reine angew. Math. **362** (1985), 197-212.
- **[KMNFLP15]** V. M. Kuleshov, V. D. Mur, N. B. Narozhny, A. M. Fedotov, Yu. E. Lozovik, V. S. Popov, *Coulomb problem for a $Z>Z_{\rm cr}$ nucleus*, Phys. Usp. **58** (2015), 785-791, doi:10.3367/UFNe.0185.201508d.0845.
- **[PG69]** W. Pieper, W. Greiner, *Interior electron shells in superheavy nuclei*, Z. Physik **218** (1969), 327-340, doi:10.1007/BF01670014.
- **[PS45]** I. Pomeranchuk, Ya. Smorodinsky, *On energy levels in systems with $Z>137$*, J. Phys. USSR **9** (1945), 97.
- **[RG77]** J. Reinhardt, W. Greiner, *Quantum electrodynamics of strong fields*, Rep. Prog. Phys. **40** (1977), 219-295, doi:10.1088/0034-4885/40/3/001.
- **[RKMRG16]** J. Rafelski, J. Kirsch, B. Müller, J. Reinhardt, W. Greiner, *Probing QED vacuum with heavy ions*, arXiv:1604.08690 (2016).
- **[RVX10]** R. Ruffini, G. Vereshchagin, S. S. Xue, *Electron-positron pairs in physics and astrophysics: from heavy nuclei to black holes*, Phys. Rep. **487** (2010), 1-140, doi:10.1016/j.physrep.2009.10.004, arXiv:0910.0974.
- **[SMR74]** G. Soff, B. Müller, J. Rafelski, *Precise values for critical fields in quantum electrodynamics*, Z. Naturforsch. A **29** (1974), 1267-1275, doi:10.1515/zna-1974-0905.
- **[ZP72]** Ya. B. Zeldovich, V. S. Popov, *Electronic structure of superheavy atoms*, Sov. Phys. Usp. **14** (1972), 673-694, doi:10.1070/PU1972v014n06ABEH004735.
