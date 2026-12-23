# Provenance

Paper: "The critical charge of the Dirac equation with a finite nucleus: comparison theorems and a certified table", author Michaël Perreault. Dates are local time (UTC-5). Commits are those of the research repository.

## Timeline

| Date | Step | Commit |
|---|---|---|
| 2026-12-21 | Probe of the topic, recorded as parked | d5334250 |
| 2026-12-21 | Pass 1: proof blueprint and Lean scaffold | 76761121 |
| 2026-12-22 | Pass 3: interval certificate, Lean axiom audit, paper | 028b9005 |
| 2026-12-22 | Pass 4: hostile referee report, credits and literature comparison, introduction | 8f1b4529 |
| 2026-12-22 | Release preparation: figure, literature and bibliography checks, PDFs | the commit that adds this file |

Working records (certificate notes, the referee report, literature and bibliography checks) are kept in the research repository. The program outputs are in `results/`.

## Authorship

- The repository does not record the words with which the author chose the question or approved the theorem statement. The author's approval of the statement is not yet recorded.
- Exploratory computation, derivations, code, checks, literature search and drafting were done by Claude (Anthropic) and Gemini (Google) under the author's direction, in December 2026. The paper states this in its "Use of AI" section. Neither is a named author.
- Named author: Michaël Perreault (ORCID 0009-0003-0017-7658). Consent to publication: given on 2026-12-23 at 13:28:29 UTC, in the words "The critical charge of the Dirac equation with a finite nucleus: comparison theorems and a certified table is good to go afaik".
- The Pass 4 referee report was written by an AI session inside the same project. It is not an external peer review.
- The floating-point computation on 949 mixtures of two shells is run by `code/two_shells.py` and its output is `results/two_shells.txt`. It is evidence for the conjecture, not a proof.
- `code/crosscheck_mpmath.py` (output `results/crosscheck_mpmath.txt`) checks in floating point that the matching function changes sign across each of the twenty certified intervals for $a_c$. It does not recheck the node conditions and is not part of the proof.
- Prior work by others is cited in the paper.
