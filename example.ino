// www.elegoo.com
// 2016.12.8

// RGB LED Pins
#define BLUE 5
#define GREEN 6
#define RED 7

// Push Switch Pins
int ledPin = 4; // Assuming this LED is controlled by the push switches
int buttonApin = 3;
int buttonBpin = 2;

// DHT Sensor
#include <dht_nonblocking.h>
#define DHT_SENSOR_TYPE DHT_TYPE_11 // Using DHT11 sensor type
static const int DHT_SENSOR_PIN = 8; // DHT sensor connected to digital pin 8
DHT_nonblocking dht_sensor( DHT_SENSOR_PIN, DHT_SENSOR_TYPE );

// --- Global Variables for Non-Blocking RGB Fading ---
int redValue = 255;  // Initial red value
int greenValue = 0;  // Initial green value
int blueValue = 0;   // Initial blue value
int fadeStep = 0;    // Tracks the current stage of the fading sequence (0, 1, or 2)
unsigned long previousFadeMillis = 0; // Stores the last time a fade step occurred
const long fadeInterval = 3; // Milliseconds between each individual color change step (1ms for smooth, fast fade)
// --- End RGB Fading Variables ---

// --- Global Variables for Water Sensor ---
int adc_id = 0; // Analog pin for water sensor (assuming A0)
int HistoryValue = 0; // Stores previous ADC value for change detection
// --- End Water Sensor Variables ---

void setup()
{
  // --- RGB Setup ---
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);
  // Initialize RGB to red
  analogWrite(RED, redValue);
  analogWrite(GREEN, greenValue);
  analogWrite(BLUE, blueValue);

  // --- Push Switch Setup ---
  pinMode(ledPin, OUTPUT);
  // Using INPUT_PULLUP for buttons means they are HIGH by default and LOW when pressed
  pinMode(buttonApin, INPUT_PULLUP);
  pinMode(buttonBpin, INPUT_PULLUP);
  // Attach interrupts for immediate response to button presses
  attachInterrupt(digitalPinToInterrupt(buttonApin), pushSwitch, FALLING); // Trigger on button press (LOW)
  attachInterrupt(digitalPinToInterrupt(buttonBpin), pushSwitch, FALLING); // Trigger on button press (LOW)

  // --- DHT and Serial Setup ---
  Serial.begin( 9600); // Initialize serial communication at 9600 baud
  Serial.println("Arduino initialized. Starting operations...");
}

// --- Push Switch Interrupt Service Routine (ISR) ---
// This function runs automatically when a button is pressed
void pushSwitch() {
  // Check which button was pressed and control ledPin accordingly
  if (digitalRead(buttonApin) == LOW) // If button A is pressed
  {
    digitalWrite(ledPin, HIGH); // Turn on the LED
  }
  if (digitalRead(buttonBpin) == LOW) // If button B is pressed
  {
    digitalWrite(ledPin, LOW); // Turn off the LED
  }
}

// --- DHT Measurement Function (Non-Blocking) ---
// This function attempts to measure temperature and humidity
// It returns true if a new measurement is available, false otherwise
static bool measure_environment( float *temperature, float *humidity )
{
  static unsigned long measurement_timestamp = millis( ); // Stores the time of the last successful measurement

  /* Measure once every three seconds. */
  if( millis( ) - measurement_timestamp > 3000ul ) // Check if 3 seconds have passed
  {
    if( dht_sensor.measure( temperature, humidity ) == true ) // Attempt to get a measurement
    {
      measurement_timestamp = millis( ); // Update timestamp if successful
      return( true ); // Return true, measurement is available
    }
  }
  return( false ); // Return false, no new measurement available yet
}

// --- Main Loop ---
void loop()
{
  unsigned long currentMillis = millis(); // Get the current time at the start of each loop iteration

  // --- Non-Blocking RGB Fading Logic ---
  // This section updates the RGB LED color one step at a time, without blocking the rest of the code.
  if (currentMillis - previousFadeMillis >= fadeInterval) {
    previousFadeMillis = currentMillis; // Update the last fade time

    switch (fadeStep) {
      case 0: // Fades out red, brings green full (Red -> Yellow -> Green)
        if (redValue > 0) {
          redValue -= 1;
          greenValue += 1;
          analogWrite(RED, redValue);
          analogWrite(GREEN, greenValue);
        } else {
          fadeStep = 1; // Move to the next fading stage
          // Ensure values are correctly set for the start of the next stage
          redValue = 0;
          greenValue = 255;
          blueValue = 0;
        }
        break;

      case 1: // Fades out green, brings blue full (Green -> Cyan -> Blue)
        if (greenValue > 0) {
          greenValue -= 1;
          blueValue += 1;
          analogWrite(GREEN, greenValue);
          analogWrite(BLUE, blueValue);
        } else {
          fadeStep = 2; // Move to the next fading stage
          // Ensure values are correctly set for the start of the next stage
          redValue = 0;
          greenValue = 0;
          blueValue = 255;
        }
        break;

      case 2: // Fades out blue, brings red full (Blue -> Magenta -> Red)
        if (blueValue > 0) {
          blueValue -= 1;
          redValue += 1;
          analogWrite(BLUE, blueValue);
          analogWrite(RED, redValue);
        } else {
          fadeStep = 0; // Cycle back to the first stage to repeat the sequence
          // Ensure values are correctly set for the start of the next stage
          redValue = 255;
          greenValue = 0;
          blueValue = 0;
        }
        break;
    }
  }
  // --- End Non-Blocking RGB Fading Logic ---

  // --- DHT Sensor Reading and Serial Printing ---
  float temperature;
  float humidity;

  // Attempt to measure environment. If true, a new measurement is available.
  if( measure_environment( &temperature, &humidity ) == true )
  {
    Serial.print( "T = " );
    Serial.print( temperature, 1 ); // Print temperature with 1 decimal place
    Serial.print( " deg. C, H = " );
    Serial.print( humidity, 1 );   // Print humidity with 1 decimal place
    Serial.print( "%" );

    // --- Water Sensor Reading (integrated into DHT print for convenience) ---
    int value = analogRead(adc_id); // Read analog value from water sensor (A0)
    Serial.print(". ADC");
    Serial.print(adc_id); // Print ADC pin number (0 for A0)
    Serial.print(" level is ");
    Serial.println(value); // Print water sensor value and move to next line
    // --- End Water Sensor Reading ---
  }
  // Note: If measure_environment() returns false, nothing is printed for DHT/water sensor in this iteration.
  // This is because the 3-second interval hasn't passed yet.
}
