/*
  SquareWave - Step 1.6, first sound

  Plays a 440 Hz square wave through the PCM5100 I2S DAC board from the
  Pico 2. 48 kHz sample rate, 16-bit, same sample sent to left and right.

  Wiring:
    GP20 -> BCK  (bit clock)
    GP21 -> LCK  (word select, always the pin after BCK)
    GP22 -> DIN  (data)

  GP23 isn't a header pin: setting it HIGH puts the Pico's power
  regulator into its low-noise mode, which helps keep hiss off the audio.

  Based on the arduino-pico I2S "SimpleTone" example
  (Sandeep Mistry, modified for RP2040 by Earle F. Philhower, III).
*/

#include <I2S.h>

// GPIO pin numbers
#define pDIN 22
#define pLRCK (pBCK + 1)
#define pBCK 20

// Create the I2S port using a PIO state machine
I2S i2s(OUTPUT, pBCK, pDIN);

const int frequency = 440; // frequency of square wave in Hz
const int amplitude = 2500; // amplitude of square wave
const int sampleRate = 48000; // Set sample rate i decided in data sheet

const int halfWavelength = (sampleRate + frequency) / (2 * frequency); // half wavelength of square wave

int16_t sample = amplitude; // current sample value
int count = 0;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, 1);
  pinMode(23, OUTPUT);
  digitalWrite(23, HIGH);

  Serial.begin(115200);
  Serial.println("I2S simple tone");

  i2s.setBitsPerSample(16);

  // start I2S at the sample rate with 16-bits per sample
  if (!i2s.begin(sampleRate)) {
    Serial.println("Failed to initialize I2S!");
    while (1); // do nothing
  }

}

void loop() {
  if (count % halfWavelength == 0) {
    // invert the sample every half wavelength count multiple to generate square wave
    sample = -1 * sample;
  }

  // write the same sample twice, once for left and once for the right channel
  i2s.write(sample);
  i2s.write(sample);

  // increment the counter for the next sample
  count++;
}
