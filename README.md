# Succulent 0.1.0.0

Succulent is a numerical simulator of the mathematical model of phyllotaxis in

> H. Ito, Y. Kabata, S. Matsutani, S. Ohmori and Y. Yamagishi,
> *A simple novel mathematical model of mathematical phyllotaxis* (submitted).

Version 0.1.0.0, the version used in the paper, is archived at Zenodo:
<https://doi.org/10.5281/zenodo.24625836>

A repulsive matter `psi` obeys the diffusion equation with sources;
mathematical leaves, represented by polygons, are generated near the center,
move and deform according to `psi` (front tracking of a moving-boundary problem).

All the libraries (`basictools`, `square`) are written by the authors.

## Directory

| directory | contents |
|-----------|----------|
| `Succulent/` | the simulator (link to `Succulent-0.1.0.0/`) |
| `square/` | grid, polygons and bitmap output |
| `basictools/` | input-file reader (`iparams`) and utilities |
| `inputs/` | input files used in the paper |
| `srctools/` | `connect.sh` (for `make pdf`), `inpconv.sh` (conversion of old input files) |
| `LICENSE` | GNU General Public License version 3 |

## Build and run

A C++20 compiler (`g++`) is required.

```
make clean; make
cd inputs
../Succulent/mains/main/Sucus.exe data#_v01.inp
```

Here data#_v01.inp generates a #-leaf phyllotaxis.

The Makefiles do not follow the dependence on the header files,
so run `make clean` before `make` after changing a header.

Output files (every `Output.interval` steps):

| file | contents |
|------|----------|
| `outF<step>.bmp` | mathematical leaves |
| `outS<step>.bmp` | `psi` |
| `outC<step>.bmp` | contour lines of `psi` |
| `out_x.csv`, `out_y.csv` | `psi` along the lines `y = Output.y` and `x = Output.x` |

In the bitmaps the `y` axis points downward.

## Input files used in the paper

| case in the paper | input file |
|-------------------|------------|
| 3-leaf | `inputs/data3_v01.inp` |
| 5-leaf | `inputs/data5_v01.inp` |
| 5-leaf (alt.) | `inputs/data5a_v01.inp` |
| 7-leaf | `inputs/data7_v01.inp` |
| 8-leaf | `inputs/data8_v01.inp` |

The same files are also in `Succulent/mains/test/test001/`.

The step `n` corresponds to the time `t = n * dt` (`dt = 0.02`),
e.g. step 18000 is `t = 360`.

## Input parameters

An input file consists of the classes `Mesh`, `Leaf`, `Diffuse`, `Progress`
and `Output`; `//` begins a comment.
The same name in different classes denotes different items
(e.g. `Progress.iterminal` and `Output.iterminal`).

### Parameters in Table 1 of the paper

| class | name | paper | meaning |
|-------|------|-------|---------|
| Diffuse | `center_radius` | `eps_s` | radius of the source at the center |
| Leaf | `init_pos` | `eps_g` | radius of the circle `C_g` where leaves are generated |
| Leaf | `init_rad` | `r_init` | radius of a new leaf |
| Leaf | `vel_translation` | `-v_c0` | translation coefficient (**negative**: toward lower `psi`) |
| Leaf | `alph_translationI` | `a_1` | nonlinear coefficient of the translation |
| Leaf | `ratio_localglobal` | `r_e` | ratio of the local gradient in the deformation |
| Leaf | `vel_enlarge0` | `b_e0` | enlargement, constant term |
| Leaf | `vel_enlargeI` | `b_e1` | enlargement, linear term |
| Leaf | `vel_enlargeII` | `b_e2` | enlargement, quadratic term |
| Leaf | `beta_enlargeI` | `b_g1` | enlargement, dependence on the gradient |
| Diffuse | `diff_coef` | `mu` | diffusion coefficient |
| Diffuse | `center_strength` | `q_0` | strength of the source at the center |
| Diffuse | `leaf_init_strength` | `q_init` | source of a leaf for age <= `t_0` |
| Diffuse | `leaf_finl_strength` | `q_final` | source of a leaf for age >= `t_1` |
| Diffuse | `leaf_age0` | `t_0` | see above (linear between `t_0` and `t_1`) |
| Diffuse | `leaf_ageI` | `t_1` | see above |
| Progress | `ibegin_leaf` | `t_birth` | step of the first birth of a leaf |
| Leaf | `init_nvs` | `N_l` | number of vertices of a leaf |
| Leaf | `init_ncpnts` | `N_g` | number of points on `C_g` |
| Leaf | `dist_min` | `r_disj` | a new leaf is generated after the newest one has moved so that its minimum distance from the origin exceeds `r_disj` |

Conversions: `v_c0 = -vel_translation`, `t_birth = ibegin_leaf * dt`.

### Parameters in the text of the paper

| class | name | meaning |
|-------|------|---------|
| Mesh | `xmin`, `xmax`, `ymin`, `ymax` | computational domain (periodic) |
| Mesh | `nx`, `ny` | numbers of grid cells |
| Progress | `dt` | time step of the diffusion |
| Progress | `interval_leaf` | leaves are updated every `interval_leaf` steps |
| Progress | `iterminal` | number of steps |
| Leaf | `type` | `typeI` (Rule 4 of the paper, default) or `typeII` |

### Hidden parameters (not used in the paper)

| class | name | meaning |
|-------|------|---------|
| Leaf | `deltat_leaves` | minimum age of the newest leaf before the next birth (a safeguard; not effective in the paper) |
| Leaf | `vel_extension` | constant outward velocity (0 in the paper) |
| Leaf | `vel_slow_age` | translation slowed by `1/(1 + vel_slow_age * age)` if positive |
| Leaf | `epsratioI_dfrm_cmp`, `epsratioII_dfrm_cmp` | numerical safeguards in the deformation of polygons |
| Leaf | `type = typeII` | another form of the deformation |
| Progress | `type` | not used |

### Screen output and files

| class | name | default | meaning |
|-------|------|---------|---------|
| Mesh | `Debug` | `true` | echo of the input data (recommended for checking the input) |
| Progress | `Debug` | `false` | detailed messages of the time steps |
| Output | `Dinterval` | `0` | one line of progress every `Dinterval` steps (0: none) |
| Output | `filehead`, `ibegin`, `iend`, `interval`, `iterminal` | | output of the bitmaps |
| Output | `x`, `y` | `0` | lines of the profiles of `psi` |

Bool values may be written as `true/false`, `ON/OFF`, `yes/no` or `1/0`.

## Converting old input files

From Succulent-0.022, `diff_eps` is renamed `diff_coef` and the old name is
not accepted. An input file of Succulent-0.021 or older is converted by

```
sh srctools/inpconv.sh old.inp > new.inp
```

which also adds `Progress.Debug` and `Output.Dinterval`.

## Printing the sources

```
make pdf
```

makes a PDF of the sources in each directory (`a2ps` and `ps2pdf` are required);
`make pdfclean` removes them (`make clean` and `make distclean` also remove them).

## History

The libraries `basictools` (including `iparams`) and `square` are original
libraries written by S. Matsutani in 2015--2019 and modified since then.
Succulent-0.010 was written by S. Matsutani on 2026.3.20 and has been
revised as follows.

| version | date | revision |
|---------|------|----------|
| 0.011 | 2026.3.28 | output functions enhanced |
| 0.012 | 2026.4.23 | nonlinearity of the velocity improved, so that the basic performance can be shown |
| 0.013 | 2026.9.14 | output of `psi` on the x- and y-axes |
| 0.014 | 2026.10.14 | display of contour lines |
| 0.015 | 2026.10.27 | a bug in the inside-outside test of polygons, found by an error check with Claude, fixed |
| 0.020 | 2026.10.30 | the half-cell inconsistency of the grids in `square` corrected; treatment of the source terms changed, with the cooperation of Claude |
| 0.021 | 2026.10.30 | some adjustments, with the cooperation of Claude (0.020 to 0.021: about 1%) |
| 0.022 | 2026.11.27 | input, output and other parts reorganized, with the cooperation of Claude (0.021 to 0.022: about 3%) |
| 0.1.0.0 | 2026.11.28 | package of version 0.1 completed, with the cooperation of Claude |

The percentages are the parts of the source code written by Claude,
an AI assistant developed by Anthropic.

## Copyright and license

Copyright (C) 2015-2026 Shigeki Matsutani

This program is free software: you can redistribute it and/or modify it
under the terms of the GNU General Public License version 3 or (at your
option) any later version. It is distributed WITHOUT ANY WARRANTY.
See the file `LICENSE` for the full text.
