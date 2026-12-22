Micro-reagent mixer | Virtual prototype
Open Mixer.html locally in a browser. It runs offline without a board.
Choose Foam bead and Start bead sweep. At 180 degrees the marker
moves half a node spacing. Choose Droplets and Start mix demo to
watch 3 seconds of illustrated contact followed by timed oscillation.
Try lowering the simulated rail to 8 V. Export CSV saves the session.

The HTML models the controller in JavaScript. It does not execute
the .ino or communicate with a USB port. The separate Mixer/Mixer.ino
implements the serial controller for an Uno-style runtime. It leaves
the physical outputs inactive. There is no Timer1 ISR or real sensor I/O.
For serial use send LF terminated commands at 115200, e.g.
SIM_STAGE:2
SET_MASS:2
SET_PHASE:180
AUTO_MIX:10
STOP
Additional inputs: SIM_POT:90, SIM_V:12, SIM_T:25, SIM_H:50.
The bead sweep and visual controls are browser-only.

Host test from this directory: g++ check.cpp -o check && ./check
The test uses simulated millis() and a stub serial port, not AVR timing.
The demo thresholds (10 V, 3 mg foam, 12 mg liquid) are illustrative.
Neither lift nor droplet contact nor contamination prevention is validated.
