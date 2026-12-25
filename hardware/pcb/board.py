"""Leak puck board. x and y are the tub's own (its middle = 0, 0)."""
from boardkit import Board, run
b = Board("leak_puck", "Leak puck board",
          outline=[(1.8, -15.1), (31.6, -15.1), (31.6, 21.7, 1.2), (1.8, 21.7)],
          texts=[("+", 8.7, 16.6, {"size": 0.9}), ("-", 8.7, 18.6, {"size": 0.9})],
          notes=["Pins as in leak_sensor.ino: D0 water contacts, D6 and D7 the two ends of the buzzer."])
b.core(xiao=(20.1, 12.6), wio=(20.1, -6.0), rot=-90, d0="WATER", d6="BUZZ_A", d7="BUZZ_B")
b.battery(plug=(4.9, 16.6), fet=(17.4, -9.6), res=(21.6, -9.6), plug_rot=90)
b.radio_caps(c10u=(26.0, -2.6), c100n=(26.0, -5.2))
B = "Water contacts"
b.jst("J2", "XH", 3, "WATER", {1: "CONTACT", 2: None, 3: "GND"}, (4.7, 3.0), 90, None, B)   # either way round
b.res("R2", "4.7M", {1: "+3V3", 2: "WATER"}, (17.4, -2.6), 0, block=B)
b.res("R3", "100k", {1: "WATER", 2: "CONTACT"}, (13.6, -5.4), 90, block=B)
b.cap("C3", "10nF", {1: "WATER", 2: "GND"}, (17.4, -5.2), 0, block=B, kind="X7R 50 V")
B = "Buzzer, driven from both ends"
b.jst("J3", "XH", 2, "BUZZER", {1: "BUZZ_1", 2: "BUZZ_2"}, (4.7, -9.2), 90, None, B)
b.res("R4", "470", {1: "BUZZ_A", 2: "BUZZ_1"}, (13.6, -9.8), 90, block=B)
b.res("R5", "470", {1: "BUZZ_B", 2: "BUZZ_2"}, (21.6, -6.0), 0, block=B)
run(b)
