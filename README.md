# ENSC351 Final Project GitHub - Main Branches

## `Integration`
Code flashed to both ESP32 microcontrollers. This has all the sensor programming along with a network.c file to handle WiFi and UDP communication between the ESP32 and the BYAI.  
**Relevant folders:** `src/`, `include/`

### Files
* `adc.cpp` - Captures raw readings from the accelerometer through the internal ADC of the ESP32.
* `accelerometer.cpp` - Converts raw voltage readings to scaled voltage.
* `hit_detector.cpp` - Converts accelerometer samples into a determination of whether there was an intentional impact on the bin.
* `breakbeam.cpp` - Reads breakbeam sensors to determine whether the status is unbroken or broken.
* `fob.cpp` - Registers remote fob button inputs.
* `rfid.cpp` - Processes RFID sensor readings and output the associated tag.
* `ultrasonicSensor.cpp` - Processes data from the ultrasonic sensors.
* `ultrasonicWrapper.cpp` - Handles simultaneous calibration and operation of two ultrasonic sensors.
* `network.cpp` - Controls WiFi connectively alongside UDP initialization and packet sending.

---

## `ScoreLogic`
Code deployed to the BYAI. This reads from UDP and processes the data obtained into usable logic to power the automatic scoreboard. An "event system" is created for each player, which tracks the order of events and status of that player's scoreboard ("scoreLogic"), giving points as needed. All computations are handled in this branch, and subsequently sent into UDP on a different port.  
**Relevant folders:** `scoreLogic/cmake_starter/app/`, `scoreLogic/cmake_starter/hal/`

### `src/`
* `eventSystem.cpp` -
* `scoreLogic.cpp` -
* `udpListener.cpp` -
* `udp_scoreboard.cpp` - 

### `hal/`
* `player.cpp` -
* `timingFunctions.cpp` -

## Scoreboard Server (part of `scoreLogic`)
Web scoreboard deployed to the BYAI along the score logic. It receives score data over UDP and displays it on a webpage.  

> **Note:** The implemented version is on the scoreLogic branch, not the separate 'scoreboard-server' branch.
 
**Relevant folders:**
`scoreLogic/ENSC351_Project-scoreboard-server/app/`
`scoreLogic/ENSC351_Project-scoreboard-server/server/`
`scoreLogic/ENSC351_Project-scoreboard-server/server/public`

### `app/`
* `udp_scoreboard.cpp` - Sends score updates over UDP to the scoreboard server. 

### `server/`
* `server.js` - Runs the Node.js web server, receives UDP score updates, and forwards them to the browser display.

### `server/public/`
* `index.html` - Defines the layout of the scoreboard web page.
* `stylesheets/style.css` - Styles the scoreboard page.
* `javascript/code.js` - Handles the client-side logic, receives updates from the server, and refreshes the displayed scores.
