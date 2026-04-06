#include <FastLED.h>
#include <CapacitiveSensor.h>

#define NUM_LEDS      16                    // Number of LEDs in the strip
#define DATA_PIN      8                     // Data pin for the LED strip
#define CAP_SEND_PIN  2                     // Send pin for capacitive sensor
#define CAP_RECV_PIN  4                     // Receive pin for capacitive sensor
#define CAP_THRESHOLD 180                   // Threshold for touch sensing
#define CAP_SAMPLE    12                    // Sample size for touch sensing
#define CAP_COUNTER   5                     // Counter size for touch sensing
#define BG_PURPLE     CHSV(214, 148, 200)   // Background purple (0x802d90)
#define BG_2          CHSV(214, 148, 250)   // BG?

CRGBArray<NUM_LEDS> leds;
CapacitiveSensor sensor = CapacitiveSensor(CAP_SEND_PIN, CAP_RECV_PIN);
int mode, counter;

void setup() {
  // Initialize the LED strip
  FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);
  FastLED.clear();

  //Serial.begin(9600);

  sensor.reset_CS_AutoCal();
  sensor.set_CS_AutocaL_Millis(0xFFFFFFFF); 
}

void loop() {
  long capValue = sensor.capacitiveSensor(CAP_SAMPLE);
  //Serial.println(capValue);

  if (capValue >= CAP_THRESHOLD) counter++;
  else counter = 0;

  // Switch-on delay to prevent flickering
  if (counter >= CAP_COUNTER) mode = 2;
  else mode = 1;

  switch (mode) {
    case 0: {
      wavePattern(BG_PURPLE, 30, 1);   // color, speed, forward direction
      break;
    }
    case 1: {
      drawTwinkles(leds);
      break;
    }
    case 2: {
      rainbow_wave(20, -10);   // Speed, delta hue values
      break;
    }
  }
}
