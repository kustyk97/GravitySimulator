# Task name
Random mass-point appearance

## Description
Give each simulated object a random, stable color and make the rendered circle size depend on its mass.

## Completed work

Assigned each simulation widget's mass points randomized HSV colors at initialization and reused the stored colors for every repaint, including matching translucent halos. Added widget tests for stable rendering across frames, randomized appearances across widget initializations, and increasing radius for representative increasing masses. Added guidance for caching randomized per-object colors. The focused widget tests and application build passed. The full CTest run reported the existing model test failure for the default scenario's expected symmetric binary pair.
