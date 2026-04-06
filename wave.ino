#define WAVE_WIDTH 5      // Number of LEDs lit in the wave

// Function to create a wave effect with variable brightness
void wavePattern(CRGB color, int speed, int direction) {
  static int position = 0;  // Keeps track of wave position

  // Clear the LED strip
  fill_solid(leds, NUM_LEDS, BG_PURPLE);

  // Create a wave with WAVE_WIDTH number of LEDs lit at the same time
  for (int i = -WAVE_WIDTH/2; i <= WAVE_WIDTH/2; i++) {
    int ledPos = position + i;
    
    // Wrap the position around if it goes out of bounds
    if (ledPos >= NUM_LEDS) ledPos -= NUM_LEDS;
    if (ledPos < 0) ledPos += NUM_LEDS;
    
    // Calculate brightness, with the center LED being the brightest
    //uint8_t brightness = 255 - abs(i) * (255 / (WAVE_WIDTH / 2 + 1));
    uint8_t brightness = 255 - abs(2 * i);
    
    // Set the color with the adjusted brightness
    leds[ledPos] = CHSV(214, 148, brightness);
    //leds[ledPos].fadeLightBy(255 - brightness);
    
  }

  // Show the updated LED colors
  FastLED.show();

  // Update the position based on the direction
  if (direction == 1) {
    position++;
    if (position >= NUM_LEDS) position = 0;
  } else {
    position--;
    if (position < 0) position = NUM_LEDS - 1;
  }

  // Control the speed of the wave
  delay(speed);
}
