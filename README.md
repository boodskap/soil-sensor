# Soil Sensor

A small solar soil moisture sensor that you can print and build yourself. It stands in a pot or a garden bed, measures how wet the soil is, and tells you when the plant needs water. It reports by LoRa to a [home receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway.

![The soil sensor with its solar panel, probe and two stakes](docs/images/hero.png)

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.

## What it does

- **Says when to water.** Each sensor has its own limit. Below it, the receiver shows a warning, which ends once the soil is clearly wet again.
- **Is made to resist corrosion.** The probe is capacitive: it senses the soil through its coating, and no bare metal has to touch the soil. Its electronics are cast in epoxy.
- **Runs on sunlight.** A 68 × 37 mm solar panel charges a 500 mAh lithium battery inside.
- **Is small.** The body is 74 × 46 mm and stands about 94 mm above the soil.
- **Works with the home receiver or LoRaWAN.** You can switch it later without opening it. Either way, the readings can go on to [Boodskap](https://boodskap.io), an IoT platform.
- **Takes settings by radio.** Calibrate it and set its limit from the receiver's web page or from the gateway.

```mermaid
flowchart LR
  A[Soil sensor] -- LoRa --> R[Home receiver]
  B[Other sensors] -- LoRa --> R
  C[Soil sensor] -- LoRaWAN --> G[Gateway and network server]
  R --> D[Display and web page]
  R -- home Wi-Fi --> S[Boodskap]
  G --> S
```

## Contents

[Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Calibration](#calibration) · [LoRaWAN](#using-a-lorawan-gateway) · [Limits and cautions](#limits-and-cautions) · [Packaging](#packaging)

## How it fits together

![Cutaway of the soil sensor in a pot](docs/images/cutaway.png)

![Exploded view of the soil sensor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified.

## Parts and cost

One sensor costs about **₹2,050** in parts, plus about ₹660 for the case and assembly materials, before delivery. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves up to 64 sensors. These are Indian shop prices seen in December 2026, so check them before you order.

| Part | Qty | About ₹ |
|---|---|---|
| **Electronics** | | **2,046** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| Capacitive soil moisture sensor V2.0, 98 × 23 mm ([Robocraze](https://robocraze.com/products/analog-capacitive-soil-moisture-sensor)) | 1 | 51 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| S8550 or BC327 transistor, 1 kΩ, 100 kΩ | 1 each | 20 (est.) |
| **Case and assembly** | | **about 660 (mostly est.)** |
| ASA filament, about 100 g | | 110 |
| Clear two-part epoxy, 26 g ([Paint N Hardware](https://paintnhardware.com/epoxy-adhesives/950-araldite-klear-26g.html)) | 1 | 135 |
| M2.5 screws: 4 countersunk × 10 mm (holder), 4 pan head × 10 mm (hood), 3 pan head × 14 mm (tray), 4 countersunk × 12 mm with nuts (sunshade) | | 120 |
| Neutral-cure silicone, clear varnish, foam tape, soft foam, insulating (Kapton) tape, cable ties, thin wire | | 300 |

**Buy the probe with care.** Look for the **TLC555** timer chip on it. Boards with an NE555 may not work from 3.3 V.

## Printing

Print [`00_fit_gauge_print_first.stl`](hardware/stl/00_fit_gauge_print_first.stl) before anything else. The probe should slide through its narrow slit, and a stake through its other opening. The probe's size came from sellers' pages, so yours may differ.

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and nothing needs supports. [`all_printed_parts.3mf`](hardware/all_printed_parts.3mf) holds a whole set.

| File | Copies | Walls, infill |
|---|---|---|
| `probe_holder` | 1 | 4, 40% |
| `stake_print_2` | 2 | 4, 100% |
| `base`, `sunshade` | 1 each | 4, 30% |
| `hood` | 1 | 4, 20% |
| `tray` | 1 | 3, 40% |
| `spacer_print_4` | 4 | solid |
| `wire_sleeve` | 1 | solid |

Use ASA, because the sensor stands in the sun. Use a 0.4 mm nozzle and 0.2 mm layers. Print the stakes lying flat, as they are in the file, or they will snap between the layers. **Printed the hood before 23:45 India time on 25 December 2026?** It is 3 mm lower. It still fits a hand-wired unit if it closes without pressing on the boards, but not the circuit board.

For changes, there are [a STEP file](hardware/soil_sensor.step) and the [parametric source](hardware/source). The `depth` of the stakes can be 70 to 140 mm.

## Wiring

> [!WARNING]
> **Cut the XIAO's D0 pin before you join the two boards.** The radio board has a 10 kΩ resistor from D0 to 3V3 and a small button from D0 to GND. The probe's signal is too weak for them, so with the pin left on, the soil would look drier than it is.

Do these in order:

1. Solder the battery lead to the BAT pads under the XIAO. The radio board covers them later.
2. Find D0: it is the first pin on the left with the USB socket at the top. Cut that one pin flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered on yet, pull that pin out of it instead.
3. Solder the probe's signal wire to D0 on the XIAO itself. Leave its other end free for now.
4. Join the boards. With no battery and no USB, measure between D0 and 3V3 with a meter. If it shows about 10 kΩ, the pin still touches the radio board: take the boards apart and cut it shorter.
5. Now wire the rest.

The [circuit board](#circuit-board) below can replace this wiring. The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| Transistor emitter | XIAO 3V3 |
| Transistor collector | Probe VCC |
| Transistor base | D6 through 1 kΩ, and 3V3 through 100 kΩ |
| Probe AOUT | D0 on the XIAO, **with its pin cut** |
| Probe GND | GND |

The radio board uses D1 to D5 and D8 to D10, so leave those free. Transistor pin orders differ between makers, so check the datasheet for yours.

## Circuit board

The pictures of the board are [at the top of this page](#soil-sensor).

This board can replace the wiring above. The radio boards are the same bought ones, simplified in the pictures, and the program does not change.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/soil_sensor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

Everything is in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, [the schematic](hardware/pcb/fabrication/soil_sensor_schematic.pdf), [the files for the board maker](hardware/pcb/fabrication/soil_sensor_gerbers.zip), [the parts list](hardware/pcb/fabrication/soil_sensor_parts_list.csv) and the placement file. Order 2 layers, 1.6 mm, with a lead-free finish. Fill in the shop's part numbers yourself, and check each part's direction in the maker's preview. The board and its plugs are not in the cost above.

**What differs from the wiring above**

- The board has a transistor (Q1) that protects the XIAO from a reversed battery. Check the plug with a meter all the same.
- D0 does not reach the radio board, so there is no pin to cut. Never plug the two radio boards onto each other here.
- There are two small capacitors at the radio board's supply.

| Socket | Type | What goes in |
|---|---|---|
| `BATTERY` | JST PH, 2 pins | The cell. The plug pair in the parts list above is another type |
| `SOLAR` | JST XH, 2 pins | Solar panel, + and − |
| `HEAT SW` | JST XH, 3 pins | Heat switch, on the outer two pins |
| `PROBE` | JST XH, 4 pins | V+ to the probe's VCC, AO to AOUT, G to GND. The fourth pin stays empty |

The plugs do not fit through the holes in the case. Lead the bare wires through first, then push their crimped contacts into the plug.

**Building it**

1. Solder the small parts, or have the board maker do it, then the sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, then solder the 14 pins and the two wires.
3. Solder two rows of 7 pins for the LoRa board. Plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. **Cut every pin and wire below the board to 2 mm or less.** Two pins end up close to the steel screws of the tray.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it from USB first, without the battery, and load the program. Then unplug USB, check the battery's polarity, and plug it in.
7. Screw the tray down, and **stick insulating (Kapton) tape over the heads of its three screws**. Lay the board on 2.5 mm foam tape that does not conduct. Put no screws through the board and no cable tie round it, because the battery is right below.
8. Stick a pad of soft foam, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board, between its two rows of pin tips and at the end away from its button. The closed hood then holds the board down. The gap there is 5.7 mm in the 3D model: measure yours, and take foam that is 1 to 1.5 mm thicker. The hood must close with only a light touch.

Measure your kit before you order: the height of the LoRa board's sockets and the length of its pins are our estimates. To make this a product, the next step is one board with its own certified radio module.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/soil_sensor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

Every sensor gets this same program: each one takes its own number from its chip. The receiver needs its current version, from December 2026 or later, to show the soil sensor's names.

## Assembly

Test everything on the table first, then close it up.

1. **Seal the probe's edges.** The board soaks up water through its cut edges. Brush two coats of clear varnish or epoxy on all edges below the electronics, tip included, and let it dry.
2. Solder three wires to the probe, about 120 mm long, or use its plug if it fits in the holder.
3. Slide the probe down through the slit in the holder, with its parts facing the wider side of the pocket. Its top should be 7 mm below the plate, which leaves 64 mm outside.
4. Tape the slit from below. Check once more that the probe works. Then fill the pocket with epoxy, in two or three thin pours, because a large amount at once gets hot. Keep epoxy out of the stake openings, and let it cure for a day.
5. Drop both stakes in from above. Put a ring of silicone on the plate, lead the wires through the base, and bolt the holder on with four 10 mm countersunk screws from below.
6. Finish all the soldering now, before the battery goes into the case: the boards with [D0 cut and checked](#wiring), the diodes, the heat switch, the panel's wires and the battery plug's socket. Lead the panel's wires down through the sunshade, the wire sleeve and the hood before you solder them. If you have to change the cell's own plug, cut and join one wire at a time, so that its two wires can never touch.
7. Tape the battery to the base with the heat switch touching it, and leave it unplugged. Screw the tray over them with the three **14 mm** screws. Shorter ones barely grip, and the boards could shift onto the battery.
8. Hold the two radio boards on the tray with a cable tie through the pair of slots beside them. Do not use the other pair, because the battery is below it: hold loose parts there with foam tape. The [circuit board](#circuit-board) has its own steps and needs no cable tie. Stick the antenna flat inside the hood's long wall.
9. Screw the sunshade to the hood with the 12 mm screws and nuts, bond in the panel, and seal its edge, the wire sleeve and the screws.
10. **Check the battery's plus and minus with a meter before you plug it in.** JST plugs are sold with either wire order, so do not trust the wire colors. The cell's plus must meet the wire to BAT+.
11. Plug in the battery and close the hood with four 10 mm screws.

**Putting it in the soil:** water the soil first, and open three slots with a knife. Hold the sensor by its body, not by the solar panel, and press it in until the holder touches the soil. Press the soil against the probe, because an air gap reads as dry. The housing sheds rain but must stay above standing water.

## Calibration

Every probe and every soil differs, so do this once for each sensor, after the epoxy has cured. Until then the percentages are only a rough guess.

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The sensor has its own card there.
2. Let the soil dry until you would water the plant at the latest. Open the card's settings and press **Use the reading of now** beside **Probe voltage in dry soil**.
3. Water until it drains, wait an hour, and wait for a new report. Press **Use the reading of now** beside **Probe voltage in wet soil**.
4. Set **Threshold** to the moisture, in percent, below which you want to be told. It starts at 30. Use less for a cactus and more for herbs and vegetables. 0 turns it off.

It measures every 30 minutes, and reports:

| Name | Meaning |
|---|---|
| `soil_moisture_percent` | 0 at your dry reading, 100 at your wet one. Left out when the probe fails |
| `needs_water` | yes below the threshold, until it is 5 points above it |
| `voltage_mv` | the probe's voltage, for the calibration. The wetter, the lower |
| `temperature_c` | inside the housing, not the soil |
| `battery_mv`, `charging`, `battery_low` | its battery |

The receiver can pass these on to Boodskap, where each becomes a Signal. Its README says how.

If moisture stays missing, look at `voltage_mv`:

- **It is missing too:** the D0 pin was not cut, the probe has no power, or a wire is broken. Before each reading the sensor checks D0 with the probe off, and sends no moisture if something pulls it up.
- **It is there:** the dry and wet voltages are swapped or less than 100 mV apart.

If you cut D0 on a sensor that was already calibrated, calibrate it again.

### Settings over USB

Connect the sensor by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set threshold 40`. Close the Serial Monitor and the sensor starts again with them.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4. Then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. Pass the readings on. Boodskap accepts The Things Stack's custom webhook and ChirpStack's HTTP integration, both as JSON. Follow the LoRaWAN steps in your Boodskap Space for the address and the authorization header.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

To change settings from the gateway, send a downlink on port 1. The sensor takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"threshold": 30}` | `00 07 3C` | Needs water below this moisture, in percent |
| `{"dry_mv": 2500, "wet_mv": 1300}` | `00 0C 88 27 0D A8 14` | The calibration |
| `{"period_minutes": 60}` | `00 01 A0 38` | Minutes between readings, 1 to 720 |
| `{"link": "receiver"}` | `02` | Go back to the home receiver |

## Limits and cautions

- **A guide for watering, not a laboratory instrument.** Fertiliser, temperature and how tightly the soil sits all shift the reading. It measures only the top 6 cm or so, beside the probe.
- **The probe wears.** Epoxy and varnish are meant to keep water out, but how long they last outdoors has not been tested. If the readings drift, calibrate again or replace the probe.
- **Not for controlling a valve or pump** on its own. A failed probe could leave the water off or on.
- **Battery.** Do not use a swollen, dented or unprotected cell. The heat switch acts only on solar charging, not on USB charging. With the hood off for USB, keep it dry.
- **Shade.** Under dense leaves or indoors, the panel gives little. Then plan to charge by USB.
- **Pointed stakes.** Keep the loose unit away from small children.
- **Range and battery life** have not been measured. The estimate is under 3 mAh a day with the home receiver, or several months without sun. That assumes the D0 pin is cut: left on, it would add about 3 to 4 mAh a day. LoRaWAN over a long distance uses more.
- **Strength.** In a computer estimate, the stakes held a 20 N sideways knock on the housing near its top with a factor of about 3.6 in firm soil. The sensor would tip in loose soil well before that.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules. Selling these units would need equipment type approval.

## Packaging

![The open box from above, with the soil moisture sensor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 225 x 125 x 100 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/soil_sensor`](firmware/soil_sensor) | The program. `soil_sensor.ino` and `soil_math.h` are about soil. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the parametric source |
| [`hardware/pcb`](hardware/pcb) | The circuit board: KiCad project, files for the board maker, parts list |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has the MIT license too. The board's STEP file contains 3D models of standard parts from KiCad's library, which is CC BY-SA 4.0 with an exception for use in designs.
