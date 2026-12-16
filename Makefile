# SPDX-License-Identifier: GPL-3.0-only
# Deep Fear (Sega Saturn) on satrecomp. The rules are the toolkit's (satrecomp/build.mk).
# local.mk (not in git) can say where your disc image is:  DISC = /path/to/Deep Fear (Europe) (Disc 1).cue
# Without make (plain Windows), tools/dev.py does the same steps.
GAME ?= deepfear
SR ?= satrecomp
-include local.mk
include $(SR)/build.mk
