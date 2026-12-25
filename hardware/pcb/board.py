"""Soil sensor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# The left part is 29.5 mm wide, so that the tray's cable tie at x = -13 can go round it. Keep that strip free of parts
b = Board("soil_sensor", "Soil sensor board",
          outline=[(-31.5, -19.2, 3), (34, -19.2, 4.5), (34, 20, 4.5), (-9.8, 20), (-9.8, 10.3), (-31.5, 10.3, 3)],
          texts=[("TIE", -13.0, -4.0, {"size": 0.8, "rot": 90})],
          notes=["Pins as in soil_sensor.ino: D0 probe signal (analog), D6 probe power (LOW = on)."])
# The radio boards' pins keep clear of the tray's two steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(20.3, 9.6), wio=(20.3, -9.0), rot=-90, d0="PROBE", d6="PROBE_ON", d7=None)
b.battery(plug=(-6.4, 15.4), fet=(13.9, 10.4), res=(14.1, 6.4))
b.solar(panel=(-26.2, 4.2), switch=(-26.2, -4.4), zener=(16.7, -6.4), schottky=(20.3, -6.4), zener_rot=90, schottky_rot=90)
B = "Power switch for the soil probe"
b.pnp_switch(2, "PROBE_ON", "PROBE_PWR", q=(21.5, -12.4), rb=(24.9, -12.4), rp=(27.5, -12.4), rb_rot=90, rp_rot=90, block=B)
b.jst("J4", "XH", 4, "PROBE", {1: "PROBE_PWR", 2: "PROBE", 3: "GND", 4: None}, (-26.2, -13.4), 0, {1: "V+", 2: "AO", 3: "G"}, "Capacitive soil probe")
b.radio_caps(c10u=(28.5, -5.0), c100n=(24.6, -9.2), rot10=90)
run(b)
