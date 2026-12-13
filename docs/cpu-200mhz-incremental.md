# The SH-4 CPU at 200 MHz, one small step at a time (branch cpu200-bu, started 2026-12-13 16:05)

Method (after the failed one-go attempt, docs/cpu-200mhz-bottom-up.md): start from IF + ID, fit it as a whole, and only when it closes at 5.0 ns add one small, coherent slice
(execute: a few instructions, then more; branches; memory; ...). Every step is fitted as the WHOLE design so far; a step that does not close is restructured (or split) before the next one.
Sources `rtl/bu2/`, tests `sim/bu2/`, scripts `tools/bu2_*`, fit results (summary, worst-path lists) `study/bu2/<step>/`.

Fit flow (`tools/bu2_fit.sh <top> "<seeds>" 5.0 <tag>`): Cyclone V 5CEBA4F23C8 -8, Quartus Standard 25.1, HIGH PERFORMANCE EFFORT, clock 5.0 ns, every port behind / in front of a register
(`tools/bu_wrap.py`, virtual pins), fresh copy of the sources per seed, work area deleted after the analysis. Per seed: ALM / M10K / DSP, setup slack of slow-85C and slow-0C (and the fast
corners), worst hold slack, min pulse width slack, the 80 worst setup paths of both slow corners and the full text of the 6 worst (slow-0C). Slow-0C was the worse of the two in most runs.

Acceptance rule for a step (decided here): the step is accepted when at least 3 of 4 seeds have setup slack >= 0 in all corners, the others are within -0.1 ns, and the failing paths are
named and understood. A step "closes with margin" when all seeds are >= +0.1. Hold slack and min pulse width must not be worse than the repo's usual (hold > 0, min pulse > 0).
Rule of thumb that came out of step 1: every register must be reached through at most two LUT levels (the carry chain counts as one), every wide enable / select must come from a
register (duplicated with dont_merge when it has more than ~30 loads); then the seed noise (about +-0.3 ns) no longer matters.

## Log

| step | what was added | seeds | slack per seed (worst corner) | ALM / M10K / DSP | worst path class | restructured |
|---|---|---|---|---|---|---|
