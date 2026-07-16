# Internship - Smart home

We will use the [ELEGOO UNO R3 Project "The Complete Ultimate Starter Kit"](https://de.elegoo.com/collections/stem-kits/products/elegoo-uno-most-complete-starter-kit) to build a small "Smart Home".
The kit comes with an Arduino UNO and a lot of sensors, wires and a breadboard to connect everything.

[<img src="./pictures/elegoo_kit.png" width="250"/>](./pictures/elegoo_kit.png)

Watch the [Youtube tutorial on Arduino basics](https://youtu.be/FsJuSoDJVqk?si=CxvUO_PX1WAHM7Um) to get started.

## Installation of Arduino IDE

1. Download and install the Arduino IDE (Integrated Development Environment) from [their website](https://support.arduino.cc/hc/en-us/articles/360019833020-Download-and-install-Arduino-IDE)
2. Open the Arduino IDE
3. Accept the installation of additional drivers
4. Download the instruction manual from [here](https://www.elegoo.com/blogs/arduino-projects/elegoo-uno-r3-project-the-most-complete-starter-kit-tutorial?srsltid=AfmBOoogTYMFc7i7W564M07mLfq127hzydpxZN306CdqOksJ-JI6Ovi9)

## First example - Blinking LED (Lesson 2)

Goal: Let an LED flash on and off on your Arduino board

1. Hardware setup: Connect the board to power and to the PC via USB.
2. Software setup:
    - Load the "Blink" example sketch: "File -> Examples -> 01.Basics -> Blink"
    - Have a look at the code structure
        - `setup()`: runs once after board reset
        - `loop()`: loops endlessly
    - Select your board
    - Upload the sketch and watch the LED blink!
3. Save the sketch as `Blink_YourName` and modify it such that the LED blinks more often.

## Proposed plan

We will slowly build a more complex setup by adding more and more example code to our project. \
Make sure to assign the sensor inputs and outputs to free pins on the Arduino board.

- Lesson 3: Red LED with breadboard and resistors
- Lesson 4: Red-Green-Blue LED
- Lesson 5: Push switch to turn LED of lesson 3 on and off
    - To unify this with the previous lessons, we need to use [interrupt pins 2 and 3](https://dronebotworkshop.com/interrupts/)
    - Put the code for pushing the switch into a separate function `pushSwitch()`
    - Attach that function to an interrupt: `attachInterrupt(digitalPinToInterrupt(buttonApin),pushSwitch, FALLING);`
- Lesson 12: Temperature and humidity
    - [Youtube tutorial](https://youtu.be/NSZliRa4X_s?si=aZMpxVqi1d93-y1M)
    - Make sure to install the DHT library via the zip file before flashing (see lesson 1)
    - When merging with the rest of the code, make sure that the code of the RGB LED is non-blocking
- Lesson 18: Water level detector

[<img src="./pictures/setup.png" width="250"/>](./pictures/setup.png)
