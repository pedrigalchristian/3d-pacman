
# Three-Dimensional Pacman

A simple mechatronics project that resembles a pacman eating circles in a map.

**Author:** Christian Pedrigal (cpedrigal@scu.edu)

**Date:** December 6, 2023

**Version:** 0.0.1


<center>

![](./img/green.png)

</center>
<center> <b>Figure 1.</b> Three-dimensional Pacman </center>

## Table of Contents
* [Concept](#concept)
* [Implementation](#implementation)
* [Schematics](#schematics)
* [Repository Layout](#repository-layout)
* [Building and Uploading](#building-and-uploading)
* [Videos](#videos)

## Concept
**Three-Dimensional Pacman** is a simple, mechatronics project that is gameified for users to control a car around a map in order to "collect" LEDs. 

The basic mechatronics architecture consists of three components: a sensing stage, a decision-making stage, and an actuating stage. For this game, the sensing stage consists of distance sensors locating along the roads of the map pinpoint the location of the car object. The decision-making component is the micocontroller that receives the distance measurements passed by the sensors. When time threshold has passed, the microcontroller will command the game to end. Additionally, there is a second microcontroller that is independent of the first microcontroller that controls the actuators of the car object. The actuators of this game consist of two DC motors that are attached to the car.

The map is designed such that it can be extensible to larger map designs, and the code is architected to include multiple cars that can be controlled by a central micocotnroller.

### Goal
The goal of the game is for the car object (dubbed "Pacman") to navigate the map and convert the array of LED lights (simply dubbed "collecting the lights") to **green** before the time runs out. The map is drawn like an "H".

<center> 

![](./img/pacman.png)

</center>

<center> <b>Figure 2.</b> Car object also known as "Pacman" </center>

### Gameplay 
The time for this game is 45 seconds. The maximum amount of points that can be scored in this game is 71 points, which correspond to 71 lights. There is a requirement of 2 quarters to play the game. The player may move their Pacman forward and backward, and turn right and left in place in order to navigate the map. When a Pacman is stuck in the corner, the player may not re-position the car manually with their hands but have to reverse their Pacman out of the corner position.

### Inspiration
**Three-Dimensional Pacman** is inspired by 1980 classic arcade game [**Pac-Man**](https://en.wikipedia.org/wiki/Pac-Man), and practically by YouTube videos describing the [components](#components) implmeneted for the game such as the ["Arduino DC Motor Control Tutorial - L298N | H-Bridge | PWM | Robot Car"](https://www.youtube.com/watch?v=I7IFsQ4tQU8) and ["How To Control a LED Strip with Ultrasonic Sensor"](https://www.youtube.com/watch?v=Ny1Lv7a-qJs). 

## Components
<center>

![](./img/schematic.png)

</center>

<center><b>Figure 3.</b> Schematic of Hardware Components</center>
<br>

As aformentioned in [Concept](#concept), the game is architected based on the simple mechatronics architecture: sensors, decision-making, and actuating. This section will detail each mechatronics component as well as additional feature that are not as easily categorzed into the three categories. The colleciton of all these components can be described by the schematic shown in **Figure 3**.


### Actuators
The actuators comprise of two (2) dual shaft DC motors. There operating voltage is between 3 to 6V. At 3V, the stall torque is rated at 700 gf-cm (gram force-centimeter) and no-load speed is rated at 115 RPM. While torque nor speed was not highly prioritized in the design of the gameplay functionality, it is noted that inital testing with this DC motor found that they were powerful enough for car locomotion. Both motors are being controlled by a Dual Half H-bridge Motor Driver of the model [TB6612FNG](https://www.tinyosshop.com/motor-drivers?product_id=601) which can control two motors at an operating current of 1.2 A.

### Sensors
The sensors comprise of two (2) distance sensors, and (1) Joystick sensor. The distance sensors themselves consist of two different types of transducing. The first trasducer type is an ultrasonic sensor. This ultrasonic sensor is a [HC-SR204](https://www.sparkfun.com/products/15569) shown in Figure 4, which is commonly found in hobbyist microcontroller starter kits. Its operating range is withiin 3 to 5V and measures between 2 to 400 cm with a resolution of 0.3 cm and a measuring angle of 30 degrees. The second transducer is a Time-of-Flight (ToF) sensor. This ToF sensor is a [VL53L0X](https://www.adafruit.com/product/3317). Its operating range is within 3 to 5V and measures between 5 cm to 250 cm. Its resolution is 1 mm. Lastly, the [Joystick sensor](https://www.amazon.com/arduino-joystick/s?k=arduino+joystick) is a breakout module that operates at TTL standard that contains three primary transducers: two 5k-Ohm potentiometers that are in the X-dimension and Y-dimension, and a button. The joystick module performs initial sensor processing in order to output analog signals in two of its pins, and a digital signal in its third pin.

<center>

![](./img/ultrasonic-sensor.png)

</center>

<center> <b>Figure 4.</b> Ultrasonic sensor installed at the end of a map pathway. </center>


### Decision-Making Using Embedded Computing
The decision making of the project largely depends on at least two primary microcontrollers, and an additional micocontroller for each instance of a Pacman. The first microcontoller is a Arduino Uno, which holds the game state information (i.e. state machine) which knows the current status of the game, such as if needs coins, the game is currently in motion, or if the game is resetting. The second microcontroller is an ESP32 module. The requirement for two primary microcontrollers is such that the ESP32 allows Wifi and BLE communication between other Wifi-based components, such as other ESP32's. In [Additional Features](#additional-features-software), the Wifi communication will be discussed. Lastly, the third (or tertiary) microcontroller is another ESP32 that is attached to the Pacman object.


### Additional Features: Hardware
Additional features that are not included in the basic mechatronics architecutre are described here. There is one (1) coin acceptor of the model [CH-926](https://www.arcadexpress.com/documentos/Manual%20CH926.pdf) which is an isolated subsystem that accepts specific types of coins (after being callibrated) and returns trigger signals for each coin. Though this coin acceptor can be also be categorized as a sensor itself, it does not impact the actuation component of the game, only for the game itself to begin or not. There is an LCD screen of the model [HD44780](https://www.adafruit.com/product/198) which displays characters and has its own supported third-party library. This too, does not fall simply into one of the three categories; rather, it is seen an additional I/O peripheral from the microcontroller that helps print out information for the user. There is an array of LED lights of model [WS2812B](https://cdn-shop.adafruit.com/datasheets/WS2812B.pdf) that can be addressed individually and has its own supported third-party library. This peripheral is not necessarily an actuator, since there is no mechanism, but it is an output from the decision-making of the system. 

### Additional Features: Software
Moreover, there are software elmements that are worth discussing separately: the software state machine, and wireless communication between microcontrollers. This follows the popular Gang of Four design pattern that holds the same name "State Machine". The states are Insert2Coins, Insert1Coin, PressToStart, Score, and Reset. This is a unidirectional, unweighted graph of these states represented as nodes.

<center>

![](./img/state-machine.png)

</center>

<center> <b> Figure 5.</b> State Machine of the Pacman Game. </center>

Additionally, there is wireless communication between the primary ESP32 and the tertiary ESP32 that is attached to the Pacman. ESP32 uses the third-party library [ESP-NOW](https://www.espressif.com/en/solutions/low-power-solutions/esp-now) which allows the ESP32 to broadcast information unidirectionally to an ESP32 of a specific MAC address. Knowing the MAC adddress of the ESP32 attached to the Pacman, the primary ESP32 can send up to 250 bytes of data per packet to the Pacman. A demonstration of this can be seen in [Videos](#videos).

 
## Map Structure

<center>

![](./img/red.png)

</center>

<center> <b> Figure 6.</b> Map structure. Map is rested on top of the base, while the user interface remains detached from the map for troubleshooting. </center>

Shown below in the build of the map, built mostly of 1/2" thick plywood and 1" thick pinewood assembled by wood glue. The volume of the map is divided into three modular sections: the base, the map, and the user interface. The base is a open-lid box of dimensions 45 cm by 45 cm by 7 cm. This base functions to house the electronics from the rest of the gameplay. The map of the game is 45 by 45 cm by 5 cm. The map is designed to be an "H". The map contains through-holes where lights are installed along centerline of each pathway at a rate of 2 led lights per 3 centimeters. 

<center>

![](./img/through-holes.png)

</center>

<center><b>Figure 7.</b> Through holes on map</center>



Underneath, channels are cut so that the led light arrays can be installed without obstructing with the rest of the electronics beneath in the base. Lastly, the user interface is a 45 cm by 7 cm by 7 cm open-lid wooden box that is placed in front of the base. This user interface contains the LCD display, the joystick, and the coin acceptor, all peripherals that the user will interact with. At the top face of the interface, there is rectangular slot through-hole for the LCD display to be mounted from the underside. Additionally, there is a through-hole to manage the wiring of the joystick module.

<center>

![](./img/channels.png)

</center>

<center><b>Figure 8.</b> Channels on the underside of the map</center>

## Software Development
Main Source code is found in `/src/main-gameplay.cpp`. The parameters, includied data pins and global variables, are all hosted in the `/include/pacman_config.h`. The source code for the sender ESP32 and receiver ESP32 are found in `/esp32/src/main-sender.cpp` and ``/esp32/src/main-receiver.cpp``, respectively.


<center>

![](./img/git-log.png)

</center>

<center><b>Figure 8.</b> Full Git Log graph of project</center>
<br>

 To support  software development and its best practices, [**PlatformIO**](https://platformio.org/) was used. This allowed development workflows like Git to be utilized. Additionally, development on [VS Code](https://code.visualstudio.com/) can allow for extensions such as Intellisense and automated documentation generation.

 To see full Doxygen and C++ Ddocumentation, open `./docs/html/index.html` with your browser, such as Google Chrome or Microsoft Edge.


## Repository Layout

The repository holds two PlatformIO projects: one for the Arduino Uno that
runs the game, and one (in `esp32/`) for the wireless controller boards.

```
.
├── platformio.ini            # Arduino Uno project: one [env] per src/main-*.cpp
├── include/
│   ├── config.h              # Structs describing each peripheral's pins
│   ├── pacman_config.h       # Pin assignments and game constants (edit to rewire)
│   └── event.h               # Menu events used by MenuGraph
├── lib/
│   ├── menu_graph/           # MenuGraph: event-driven menu state machine
│   ├── state_node/           # StateNode: one named menu state
│   ├── cartoy/, pacman/      # Two-motor car drivers (TB6612FNG)
│   ├── joy_stick/            # Joystick wrapper (work in progress)
│   └── distance_reader.h     # Distance-to-LED base class (work in progress)
├── src/
│   ├── main-gameplay.cpp     # Final game: coins, LCD, sensors, LEDs, score
│   └── main-*.cpp            # Prototypes and hardware tests (one per env)
├── esp32/
│   ├── platformio.ini        # ESP32 project
│   ├── include/, lib/        # ESP32 copies of the config and car classes
│   └── src/
│       ├── main-sender.cpp   # Base ESP32: reads joystick, sends over ESP-NOW
│       ├── main-receiver.cpp # Car ESP32: receives joystick, drives motors
│       └── main-*.cpp        # Motor, MAC address, and multi-peer tests
├── docs/                     # Doxygen output, SOPs, and UML diagram
└── img/                      # Photos, schematic, and demo videos
```

| Environment | Board | What it runs |
|---|---|---|
| `gameplay` | Uno | The full game (use this one) |
| `menu_display` | Uno | LCD coin/start menu prototype |
| `light_section_display` | Uno | Menu plus LED countdown prototype |
| `single_tof_reader` | Uno | Stream one VL53L0X sensor |
| `distance_reader`, `multidistance_reader` | Uno | Multiple VL53L0X sensors on one bus |
| `i2c_scanner` | Uno | List I2C device addresses |
| `rfid_reader` | Uno | MFRC522 card reader test |
| `main`, `testing` | Uno | Scratch programs |
| `sender` | ESP32 | Joystick transmitter |
| `receiver` | ESP32 | Car motor controller |
| `pacman` | ESP32 | Motor forward/reverse bench test |
| `get_wifi_addr` | ESP32 | Print the board's MAC address |
| `ble` | ESP32 | ESP-NOW multi-peer test (incomplete) |

## Building and Uploading

Install [PlatformIO](https://platformio.org/) (see
`docs/SOP-Install-PlatformIO-IDE-Core.md`). Each environment builds only its
own `src/main-<env>.cpp`, so always pass `-e`:

```bash
# Game board (Arduino Uno)
pio run -e gameplay -t upload
pio device monitor            # 115200 baud

# Wireless controller boards
cd esp32
pio run -e receiver -t upload   # ESP32 on the car
pio run -e sender -t upload     # ESP32 in the base
```

Before flashing the sender, run `get_wifi_addr` on the car's ESP32 and copy
its MAC address into `broadcastAddress1` in `esp32/src/main-sender.cpp`.

To add a new program, copy `src/main-template.cpp` to `src/main-<name>.cpp`
and add an `[env:<name>]` section to `platformio.ini`
(see `docs/SOP-Create-New-Source-Codes.txt`).

To regenerate the API documentation, run `cd docs && doxygen Doxyfile`.

## Videos
The demo videos are too large for GitHub (over 100 MB), so they are kept
outside the repository in OneDrive under `Pictures/Projects/Pacman-3D/`:

* `demo.mov`: gameplay demo
* `wireless.mov`: wireless (ESP-NOW) car control


## Troubleshooting
There were many troubleshooting efforts involved in this project, including: Distance sensor compatability, RAM usage, joystick senstivity, and ESP32 wifi limitations.

### Distance Sensor Compatibility

For the distance sensors, it was originally planned to use multiple ToF sensors of model VL53L0X to reduce the wiring involved since they are communicate via I2C and the fact that they have a high resolution rate. However, it was found during system-level testing that multiple ToF sensors cannot be used on the same I2C bus since they have hard-coded addresses. In other words, when calling the methods of one of the sensors, the microcontroller does not know which sensor it is calling on the I2C bus. This was first initially deviated by introducing a I2C demultiplexer, which allow the demultiplexer to switch between the same-addressed devices. However, attempts of using this demultiplexer failed after finding that the sensors will still be addressed erronously unless their XSHT pin was switched off. This introduced additional complexity that ultimately led to using a completely separate sensing module, which was the Ultrasonnic Sensor.

### RAM
Much of the C++/Object-Oriented Development was scrapped for the final submission of the project, simply because the RAM and Flash memory of the Arduino Uno could not support the memory. For example, the memory size of the `VL53L0X.h` library was 530 KiB of memory, which doesn't sound like much, but it takes up approximately 35 percent of the whole RAM. The high Flash and RAM memory, empirically discovered whenever at approximately 50 percent or higher, prevented the executable file to be uploaded to the Arduino Uno. To workaround this, much of the object-oriented C++ code was reduced or simplified to smaller-sized memory and converted to a more C-based source file to reduce required memory.

<center>

![](./img/ram-space.png)

</center>

<center><b>Figure 9.</b> When using all of the custom libraries and third party libraries, particularly, the VL53L0X library, the RAM was as high 66% RAM. </center>
<br>

### Joystick Nonlinearity
The joystick module ideally was to be based on two potentiometers in two different dimensions, usually noted in the X- and Y-axes. However, early testing found that this module did not act as such. For example, in the Y-axis (representing "up" and "down" on the joystick), the Y-axis would decrease from 4095 (or 2 raised to the 12) at the upmost position, 2550 at the middle position, 0 and the downmost position; which are all expected values and demonstrate linearity. However, when the joystick moved to the middle-right, the Y-value would jump back up to 4095 even though it was expected to remain at 2550. To workaround this, the software treated the joystick more so like a D-pad instead, with many if-else statements to help linearize the coupled relationship between the Y-axis and the X-axis.


### ESP32 Wifi Limitations
The Wifi capabilities in early testing found great success; however, after integration with the rest of the car hardware, such as the motors and motor drivers, it was found that the packet deliveries were inconsistent when relying on AA batteries. This was found to be true when data packets between ESP32 modules were only failing to deliver only when the ESP32 was connected to batteries, and stopped immediately when connected to a more steady power source like a USB cable to the PC. This ultimately led to the project requiring the Pacman to be tethered to a USB cable while navigating. This negated the entire functionality of wireless communicaiton since the Pacman was then connected to a USB cable. This also impacted car movement as the the USB cable would prevent the car from performing tight turns.