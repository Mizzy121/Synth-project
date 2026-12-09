#include <Wire.h>
#include <Adafruit_ADS7830.h>
#include <I2S.h>

// GPIO pin numbers
#define pDIN 22
#define pLRCK (pBCK + 1)
#define pBCK 20

Adafruit_ADS7830 ad7830;
I2S i2s(OUTPUT, pBCK, pDIN);

//constants
const int amplitude = 5000; // amplitude of square wave 
const int Fs = 48000; // Set sample rate i decided in data sheet
const int TABLESIZE = 1024;  // entries in one wave cycle
const float f = 110;  // test pitch

//variables
float phase1 = 0;
float phaseStep1;

float sineTable[TABLESIZE];

int16_t sample; // current sample value

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, 1);
  pinMode(23, OUTPUT);
  digitalWrite(23, HIGH);    //low ripple regulator mode 
  phaseStep1 = f * TABLESIZE / Fs; //table entries to move each sample

  Serial.begin(115200);
  while (!Serial) delay(10);   // debugging only, remove later
  Serial.println("Wavetable oscillator");
  Serial.println("Wavetable oscillator");
  Serial.println(phaseStep1, 6);

  i2s.setBitsPerSample(16);

  //prepare the data
  for (int k = 0; k < TABLESIZE; k++) { 
  //   start         keep going while   after each pass
    sineTable[k] = sin(2.0 * PI * k / TABLESIZE);  // one cycle, values from -1 to 1
  }

  // start the hardware
  // start I2S at the sample rate with 16-bits per sample
  i2s.setBitsPerSample(16);
  if (!i2s.begin(Fs)) {
    Serial.println("Failed to initialize I2S!");
    while (1); // do nothing
  }
  // start the ads board
  if (!ad7830.begin()) {
    Serial.println("Failed to initialize ADS7830!");
    while (1);
  }
}

void loop() {
  //for (uint8_t ch = 0; ch <= 1; ch++) {
    //uint8_t value = ad7830.readADCsingle(ch, INTERNAL_REF_OFF_ADC_ON);
    //Serial.print(value);
    //if (ch < 1) {
      //Serial.print(",\t");
    //}
  //}

  int idx1 = (int)phase1; //turns phase1 into a table position
  sample = sineTable[idx1] * amplitude; //read the table and scale it 
  i2s.write(sample); //left 
  i2s.write(sample); //right 
  phase1 = phase1 + phaseStep1; //move on

  if (phase1 >= TABLESIZE) {
    phase1 = phase1 - TABLESIZE; //wrap, keeping the leftover value
  }
}


