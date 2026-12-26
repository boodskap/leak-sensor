# Leak Sensor

A small battery puck that lies on the floor under a sink, a washing machine or a water purifier. When water reaches it, it beeps and tells a [home receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway at once. You can print and build it yourself.

![The leak puck in its cradle, beside the optional probe on a lead](docs/images/puck.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Feels a thin film of water.** Four stainless screw heads hang about 1 mm above the floor. They are looked at every second.
- **Tells you at once.** By design, a leak is reported within about two seconds. It is told again every 10 minutes while it stays wet, and once more when it is dry.
- **Beeps by itself.** It is heard near the puck even when the receiver or the internet is down. The beep can be turned off.
- **Runs about a year on a charge.** That is [worked out, not measured](#battery-life).
- **Snaps out to charge.** Lift it out of its cradle, open the rubber plug and use any USB-C cable and charger.
- **Small.** 69 × 49 × 27 mm, or 96 × 54 mm on the floor with the cradle.
- **Home receiver or LoRaWAN.** Each puck can use either, and you can switch it later without opening it. Both can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

```mermaid
flowchart LR
  A[Leak puck] -- LoRa --> R[Home receiver]
  B[Leak puck] -- LoRaWAN --> G[Gateway and network server]
  R --> D[Warning on display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

There is no solar panel. A cupboard under a sink is far too dark for one: a small panel gives next to nothing there, so a larger battery does the job.

## Contents

[Parts and cost](#parts-and-cost) · [Printing](#printing) · [Circuit board](#circuit-board) · [Wiring by hand](#wiring-by-hand) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Using it](#using-it) · [Battery life](#battery-life) · [LoRaWAN](#using-a-lorawan-gateway) · [Limits and cautions](#limits-and-cautions) · [Packaging](#packaging)

## How it fits together

![Cutaway of the leak puck in its cradle on a wet floor](docs/images/cutaway.png)

The case is one watertight tub up to the USB opening, whose lower edge is about 10 mm above the floor. The whole puck lifts out of the blue cradle to be charged.

![Exploded view of the leak puck with every part named](docs/images/exploded.png)

From below, you can see the two pairs of contact screws and the four feet:

![The underside, with two pairs of contact screws and the feet](docs/images/underside.png)

The pictures are drawn from the 3D model. The boards are simplified, and the antenna and wires are left out.

## Parts and cost

One puck costs about **₹2,000** in parts, plus about ₹250 for the case and assembly materials, before delivery. The bare circuit board comes on top: its price depends on the maker and on how many you order. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors. Prices were seen in December 2026, and those marked "est." are estimates.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,000** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| LiPo cell 103035, 3.7 V 1000 mAh, with protection board | 1 | 250 (est.) |
| Passive piezo buzzer TDK PS1240, 12.2 mm ([DigiKey India](https://www.digikey.in/en/products/detail/tdk-corporation/PS1240P02BT/935930)) | 1 | 53 |
| [Circuit board](#circuit-board), bare | 1 | ask the maker |
| Small parts for it: [parts list](hardware/pcb/fabrication/leak_puck_parts_list.csv) | 1 set | 100 (est.) |
| Plugs with wires: JST PH 2-pin (battery), XH 3-pin (water), XH 2-pin (buzzer). Two 1×7 pin rows | 1 set | 80 (est.) |
| **Case and assembly** | | **250 (est.)** |
| PETG filament, about 37 g, and TPU filament, about 3 g | | 50 |
| Stainless M3 × 8 mm pan head screws (4), with nuts and solder tags | | 40 |
| M2.5 × 8 mm pan head screws (4) | | 10 |
| Neutral-cure silicone, foam tape, thin wire, heat-shrink | | 150 |

No Indian shop with this exact cell in stock is confirmed yet. Any protected 3.7 V LiPo cell up to 35 × 30 × 12 mm fits. The common 503035 (500 mAh) works too, for roughly half the time.

You also need a soldering iron, a USB-C cable and a USB charger.

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and none needs supports. The two 3MF files hold whole plates, one for each material. [The STEP file](hardware/leak_puck.step) and [the parametric source](hardware/source) are there for changes.

| File | Copies | Material |
|---|---|---|
| `tub`, `lid`, `cradle` | 1 each | PETG |
| `usb_plug_TPU` | 1 | TPU |
| `foot_TPU_print_4` | 4 | TPU |
| `lead_probe_optional` | 1, with 4 more feet | PETG |

Use a 0.4 mm nozzle, 0.2 mm layers and 4 walls. Print the tub with 30% infill and slowly, because its floor and walls keep the water out.

**Test the tub before you build into it:** seal the screws, let the silicone cure, stand the tub in 8 mm of water for an hour, and check that it stays dry inside.

## Circuit board

The pictures of the board are [at the top of this page](#leak-sensor).

The board is 30 × 37 mm and replaces all the hand wiring. The two radio boards are the same bought ones, now side by side, and the program does not change. It also protects the XIAO against a reversed battery.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it. Measure your radio kit first too: the height of its sockets (8.5 mm) is assumed.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/leak_puck_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

Everything is in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, [the schematic](hardware/pcb/fabrication/leak_puck_schematic.pdf), [an assembly drawing](hardware/pcb/fabrication/leak_puck_assembly_drawing.pdf), [the files for the board maker](hardware/pcb/fabrication/leak_puck_gerbers.zip), and the parts and placement lists. Order it with 2 layers, 1.6 mm thick, with a lead-free finish. The shop part numbers are left empty: choose them, and check each part's direction in the maker's preview.

| Socket | What goes in |
|---|---|
| `BATTERY`, PH 2-pin | The cell. Plus and minus are printed beside it, and sellers do not agree on the order, so check with a meter |
| `WATER`, XH 3-pin | The contact screws, on the outer two pins: one screw of each pair to one pin, the other screw of each pair to the other. The middle stays empty |
| `BUZZER`, XH 2-pin | The buzzer, either way round |

**Put it together in this order:**

1. Solder the small parts, or have the maker do it, and then the three sockets. Clean off the flux around R2, R3 and C3 well: a film of it can look like water.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. **Do not cut the D0 pin here.** Put the XIAO on, with its USB socket at the edge marked USB and the two wires through the two inner holes. Check that the wires touch nothing else, solder the 14 pins and the wires, and cut them to 2 mm or less.
3. Solder the two pin rows for the LoRa board, and plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Never plug it straight onto the XIAO here. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it from USB first, without the battery, and load the program. Then take the USB cable off, check the battery's plus and minus with a meter, and plug it in.

## Wiring by hand

This is for trying the program on the table before you have a board. **The case is made for the circuit board.** By our estimate, the two radio boards plugged onto each other are too tall for its USB opening. The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

> [!CAUTION]
> **Without our circuit board, cut the XIAO's D0 pin before you plug the two radio boards together.** The radio board has its own 10 kΩ resistor from D0 to 3V3, and a button from D0 to GND. If the pin is left whole, water cannot pull D0 low, and the puck **never reports a leak**.

1. With the USB socket at the top, D0 is the first pin on the left. Cut it flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered yet, pull that one pin out of it instead.
2. Solder the battery lead to the BAT pads under the XIAO, and the contact wire to D0 on the XIAO itself.
3. Plug the boards together. Before anything else is wired to D0, and with no battery and no USB, measure between D0 and 3V3. The meter must not show about 10 kΩ. If it does, the pin still touches.
4. Wire the rest as shown here.

![Wiring diagram with every part named, and the D0 pin marked to be cut](docs/images/wiring.png)

| From | To |
|---|---|
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| 3V3 | D0, through 4.7 MΩ |
| D0 on the XIAO, its pin cut | GND, through the 10 nF capacitor |
| D0 | One screw of each pair, through 100 kΩ |
| GND | The other screw of each pair |
| D6 | One leg of the buzzer, through 470 Ω |
| D7 | The other leg of the buzzer, through 470 Ω |

The radio uses D1 to D5 and D8 to D10, so leave those free.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/leak_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

The puck beeps once when it starts. **Ten quick beeps mean that it cannot feel water,** most likely because the D0 pin was not cut in a unit wired by hand, or because something on the circuit board touches D0. They come back every minute until it is put right, and the receiver shows "Sensor needs checking". This self-test runs at the start and before each usual report. It does not find a broken wire to the contacts, so the [wet test](#the-wet-test) is needed too. Load the newest program into the receiver as well, so that it knows both warnings.

## Assembly

Test everything on the table first: a drop of tap water across each pair of screws should make it beep.

1. Put the four contact screws through the floor from below, with a little silicone under each head. Add a solder tag and a nut inside, and tighten gently.
2. Glue the four feet into their seats. Let the silicone cure, and do the water test above.
3. Bond the buzzer into its round seat with a ring of silicone, its opening on the sound hole.
4. Solder the wires of the water plug to the tags. Cover the screw ends with heat-shrink or silicone, so that nothing can touch the battery.
5. Glue the rubber plug's peg into its small seat beside the USB opening.
6. Finish all soldering. Then lay the board on 2.5 mm of foam tape that does not conduct, USB socket at the opening and its other edge against the thick fence, which takes the push of the cable. Try a cable before you press it down.
7. Stick the battery flat in its corner with foam tape. Never press, bend or pierce it.
8. Stick the antenna flat under the lid, as far from the battery and the board as its cable allows.
9. Plug in the water contacts and the buzzer, and the battery last. Close the lid with the four side screws. A thin line of silicone under the lid keeps splashes out.
10. Do the wet test below.

### The wet test

**Do this with every puck you build, before you rely on it,** and again after each charge or repair:

1. Set up the receiver, and check that the puck shows "no" for a leak.
2. Lay a wet cloth or a spoonful of tap water under the back left pair of screws only. The puck must beep, and the receiver must show the leak, within a few seconds.
3. Dry it and wait until the receiver says that it is dry. Do the same with the front right pair.

If either pair stays silent, do not use the puck. Check the water plug and the wires to the screws, and then the D0 pin.

## Using it

1. Put the cradle where water would run first, such as beside the trap or a hose joint. Fix it with double-sided tape. Water runs in under its arches.
2. Press the puck in until both sides click. The feet must stand on the floor itself.
3. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The puck has its own card there, where you can name it.
4. Try it there with a spoonful of water, as in the [wet test](#the-wet-test).

After a leak, dry the floor and the underside. It reports "dry" by itself.

**To charge it,** take the puck out, dry it, open the rubber plug and connect a USB-C cable away from the water. A full charge takes a night. Press the plug back in firmly before the puck goes back on the floor.

### A place it does not fit

The puck is 27 mm high. For a lower gap, such as under a washing machine, print the optional probe. It is a second pair of contacts on a two-core lead, up to about 2 m long. Drill through the 3.4 mm mark on the back of the tub, wire the lead to the same two lines as a pair of screws, and seal both ends with silicone. The cradle's end holes then let you screw the puck to a wall.

### What it reports

| Name | Meaning |
|---|---|
| `leak` | yes or no |
| `sensor_fault` | yes when the self-test finds that the puck cannot feel water |
| `temperature_c` | inside the puck |
| `battery_mv`, `charging`, `battery_low` | its battery |

### Settings

They can be changed on the receiver's web page, from a LoRaWAN gateway and over USB.

| Name | At first | Meaning |
|---|---|---|
| `period_s` | 10800 | Seconds between the reports that say "still here". Leaks do not wait for them |
| `threshold` | 1000 | Wet below this many kilohms. Lower it if a damp floor gives false alarms, raise it for very pure water |
| `buzzer` | 1 | 0 for no beeping at a leak. A failed self-test still beeps |

For USB, open the Arduino IDE's Serial Monitor with line ending "New Line" and type `help`. Close it and the puck starts again with the new settings.

## Battery life

Expect to charge it about **once a year**. The estimate is 11 to 16 months for a new 1000 mAh cell at the home receiver. It has not been measured.

| Per day | About mAh |
|---|---|
| Sleeping, at 20 µA (at 50 µA) | 0.5 (1.2) |
| Looking at the contacts every second | 0.05 |
| 8 reports | 0.07 |
| The cell's own loss, taken as 3% a month, and its protection board | 1.1 |
| **Together** | **1.7 (2.4)** |

This counts 85% of the cell's capacity. The receiver shows the battery and warns when it is low. LoRaWAN over a long distance uses more. So does a leak, but only while it lasts.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the puck by USB and type `show` to see its DevEUI. Register it as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. Make the network server or Boodskap alert you when `leak` or `sensor_fault` is true.

To change settings, send a downlink on port 1. The puck takes it after its next report, which can be three hours away.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 360}` | `00 01 C0 D1 02` | Minutes between the usual reports, 1 to 720 |
| `{"threshold": 500}` | `00 07 E8 07` | Wet below 500 kΩ |
| `{"buzzer": 0}` | `00 08 00` | No beeping at a leak |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

The puck keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. Alarms may pass it: up to six at a time, and then one an hour.

## Limits and cautions

- **Do not rely on it alone.** It cannot stop the water, a radio message can get lost, and a leak that runs the other way misses it. Use more than one where damage would be costly.
- **If nobody hears it,** it tries ten times in about 8 minutes, and then every 10 minutes until it gets through. It keeps beeping while it is wet. This uses more of the battery.
- **Only on the floor.** It resists a puddle and splashes. It is not made to lie under water, or in the wet area of a bathroom.
- **Water only.** Oil and very pure water conduct too little to be felt. Tap water and purifier water should be fine, but have not been tested.
- **Metal and range.** A steel sink or a machine beside the puck weakens the radio. Try the place before you fix the cradle.
- **Loudness** has not been measured. The buzzer is small and sits in a closed case.
- **Battery.** Do not use a swollen, dented or unprotected cell. If water got inside the puck, unplug the battery, do not charge it, and replace it.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules. Selling these units would need equipment type approval.

## Packaging

![The open box from above, with the leak sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 175 x 150 x 85 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This is a proof of concept. The next step for a company is one board with its own certified radio module in place of the two bought ones, tested for water, drops and battery life, with the approvals for its country.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/leak_sensor`](firmware/leak_sensor) | The program. `leak_sensor.ino` and `leak_logic.h` are about leaks. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the parametric source. [`pcb`](hardware/pcb) is the circuit board |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The circuit board's 3D file contains models from [KiCad's library](https://gitlab.com/kicad/libraries/kicad-packages3D) (CC BY-SA 4.0, with an exception for designs). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too.
