# Team 2071

**PARKVERSE · Tech Tamayuz Internship**  
*Predict. Navigate. Park Smarter.*

**[Open the PARKVERSE project in Canva](https://canva.link/ds2wmby1ahtpucf)**

A driver sees one available parking space. What happens if another car gets there first? PARKVERSE explores how to guide drivers before they reach a busy entrance.

Our Arduino Uno classroom model starts with **one parking space and one gate**. It checks whether the space is free, detects a car at the entrance, sets the red or green light and controls a small servo.

| Parking entrance concept | Arduino model layout |
| :---: | :---: |
| [![A car passes the raised gate while the sign shows a free space](media/parking-entrance.webp)](media/parking-entrance.webp) | [![Illustration of the Arduino, model car, sensors, LEDs and servo gate](media/arduino-model.webp)](media/arduino-model.webp) |

## Choose a sketch

| Sketch | What it does |
| --- | --- |
| [TeamOriginal.ino](sketches/TeamOriginal/TeamOriginal.ino) | The original team submission. It treats a missing echo as 400 cm. See the timing issue below. |
| [OneBay.ino](sketches/OneBay/OneBay.ino) | Reviewed version for the demo. It uses the same pins, shows missing readings and checks that the entrance stays clear. |

Copy **one** sketch into the Arduino editor. Both use the standard Servo library.

## Original code screenshots

Select an image to view it at full size. All three come from [the team's original sketch](sketches/TeamOriginal/TeamOriginal.ino).

| 1. Pins and setup | 2. Gate and lights | 3. Status and main loop |
| :---: | :---: | :---: |
| [![Pin assignments, settings and sensor setup](media/code/01-setup.webp)](media/code/01-setup.webp) | [![Distance calculation, gate movement and LED control](media/code/02-gate-and-lights.webp)](media/code/02-gate-and-lights.webp) | [![Serial output and the conditions for opening and closing the gate](media/code/03-status-and-loop.webp)](media/code/03-status-and-loop.webp) |

## How it works

```mermaid
flowchart LR
    B["Bay sensor or button"] -->|D2| A["Arduino Uno"]
    A -->|D6 trigger| U["Ultrasonic sensor"]
    U -->|D7 echo| A
    A -->|D4 and D5| L["Availability lights"]
    A -->|D9| S["Gate servo"]
    A --> M["Serial Monitor"]
```

The green light means the space is free. The red light means it is occupied. The lights show the status of the parking space independently of the gate position.

## Tinkercad wiring

Use an Arduino Uno R3, a four-pin ultrasonic distance sensor, a micro servo, two LEDs, two 220-ohm resistors and a pushbutton to simulate the bay sensor.

| Part | Uno pin | Connection in the simulation |
| --- | --- | --- |
| Bay input | D2 | Connect a pushbutton between D2 and GND using opposite contact pairs. Hold it down for occupied and release for free. An active-low IR module can supply the same signal. |
| Green LED | D4 | D4 through a 220-ohm resistor to the anode. Cathode to GND. |
| Red LED | D5 | D5 through a separate 220-ohm resistor to the anode. Cathode to GND. |
| Ultrasonic sensor | D6 and D7 | TRIG to D6 and ECHO to D7. VCC to 5V and GND to GND. |
| Micro servo | D9 | Signal to D9, power to 5V and ground to GND in the simulation. |

## Try the demo

1. In Tinkercad Circuits, wire the parts as shown above. In the text editor, paste [OneBay.ino](sketches/OneBay/OneBay.ino).
2. Start the simulation. Open the Serial Monitor at 9600 baud. Set a distance of 25 cm and release the button. The green light should be on and the gate closed.
3. Set the distance to 8 cm. The gate should open to 90 degrees.
4. Hold the button down. The red light should turn on. Keep the target close and the gate should stay open.
5. With the button still down, move the target to 25 cm. The gate should close to 0 degrees once both timing conditions below are met.
6. Bring the target back to 8 cm while the button is still down. The full bay should prevent a new opening.

Example output when the car approaches a free bay

```text
SLOT:FREE,AVAIL:1,GATE:OPEN,DIST:8.0cm
```

## Timing issue and fix

The original sketch opens at a valid distance of 15 cm or less if the bay is free. Three seconds after opening, a missing echo can be mistaken for a clear lane because the original function returns 400 cm on timeout.

In the reviewed sketch, a missing reading produces `NO_ECHO`. The gate keeps its current position and the clear timer resets. Closing requires **both** a minimum of three seconds since opening and at least half a second of continuous valid readings above 15 cm. A returning car or a long sampling gap restarts the clear timer.

## What we tested

All 11 automated checks passed on a computer with simulated Arduino inputs. They cover occupancy, gate timing, missing readings, recovery, a returning car, a sampling gap, the 15 cm threshold, measurement spacing and clock rollover. These checks exercise the reviewed code. A live Tinkercad run and physical hardware tests still need separate verification.

To repeat the [logic tests](tests/one.cpp) with a C++ compiler, run these commands from the repository root.

```sh
g++ -std=c++11 -Wall -Wextra -Werror -Itests/mock tests/one.cpp -o parkverse-test
./parkverse-test
```

The [test stand-in](tests/mock/Servo.h) is only for desktop tests. Keep it out of the Arduino project.

## Next steps

In the proposed app, a driver heading to the cinema could receive a voice suggestion about 500 metres before reaching the mall. The app would compare expected availability, incoming cars, queue time and walking distance. For example, two available spaces could both be taken by two earlier arrivals if nobody leaves. The app would then suggest another entrance.

The concept film illustrates a two-space variation. The code here controls **one space**. Camera recognition, prediction, a shared database and map guidance remain future work. The current design is a classroom demonstration only.

## Credits and references

Team 2071 supplied the original sketch. The reviewed version, tests and documentation were prepared with AI assistance.

- [Arduino distance pulse timing](https://docs.arduino.cc/language-reference/en/functions/advanced-io/pulseIn/)
- [Arduino pull-up input modes](https://docs.arduino.cc/language-reference/en/variables/constants/inputOutputPullup/)
