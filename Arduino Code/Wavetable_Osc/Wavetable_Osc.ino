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
const int KnobEvery = 480; // How many samples between each knob read, 480 so audio isn't chocked

//variables
int KnobCounter = 0;
int LastNote1 = -1;
int Knob1;
int Note1; 
float F1;
float phase1 = 0;
float phaseStep1;
float NoteF1;

int LastNote2 = -1;
int Knob2;
int Note2; 
float F2;
float phase2 = 0;
float phaseStep2;
float NoteF2;

float sineTable[TABLESIZE];

int16_t sample; // current sample value

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, 1);
  pinMode(23, OUTPUT);
  digitalWrite(23, HIGH);    //low ripple regulator mode 

  Serial.begin(115200);
  Serial.println("Wavetable oscillator");

  i2s.setBitsPerSample(16);

  //prepare the data
  for (int k = 0; k < TABLESIZE; k++) { 
  //   start         keep going while   after each pass
    sineTable[k] = sin(2.0 * PI * k / TABLESIZE);  // one cycle, values from -1 to 1
  }

  // start the hardware
  // start I2S at the sample rate with 16-bits per sample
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

  int idx1 = (int)phase1; //turns phase1 into a table position
  int idx2 = (int)phase2; //turns phase2 into a table position
  sample = (sineTable[idx1] + sineTable[idx2]) * amplitude; //read the table and scale it 
  i2s.write(sample); //left 
  i2s.write(sample); //right 

  phase1 = phase1 + phaseStep1; //move on
  phase2 = phase2 + phaseStep2;

  KnobCounter = KnobCounter + 1;
  

  if (phase1 >= TABLESIZE) {
    phase1 = phase1 - TABLESIZE; //wrap, keeping the leftover value
  }

  if (phase2 >= TABLESIZE) {
    phase2 = phase2 - TABLESIZE; //wrap, keeping the leftover value
  }

  if (KnobCounter >= KnobEvery) {
    KnobCounter = 0; //Sets the knob sample counter to 0 

    Knob1 = ad7830.readADCsingle(0, INTERNAL_REF_OFF_ADC_ON); //reads knob1 to channel 0
    Knob2 = ad7830.readADCsingle(1, INTERNAL_REF_OFF_ADC_ON); //reads knob2 to channel 1

    NoteF1 = (60.0/255.0)*Knob1+24; // current note of osc1

    NoteF2 = (60.0/255.0)*Knob2+24; // current note of osc2

    if (fabs(NoteF1 - Note1) > 0.75) {
      Note1 = round(NoteF1);
    }

    if (abs(NoteF2 - Note2) > 0.75) {
      Note2 = round(NoteF2);
    }

    F1 = 440.0*pow(2.0, (Note1-69)/12.0); // frequency of current note
    F2 = 440.0*pow(2.0, (Note2-69)/12.0);

    phaseStep1 = F1 * TABLESIZE / Fs; //table entries per sample 
    phaseStep2 = F2 * TABLESIZE / Fs;

    if (Note1 != LastNote1) {
      Serial.print("Oscillator 1 ");
      Serial.print(Knob1);
      Serial.print(", ");
      Serial.print(Note1);
      Serial.print(", ");
      Serial.println(F1);   
      LastNote1 = Note1;
    }
    if (Note2 != LastNote2) {
      Serial.print("Oscillator 2 ");
      Serial.print(Knob2);
      Serial.print(", ");
      Serial.print(Note2);
      Serial.print(", ");
      Serial.println(F2);   
      LastNote2 = Note2;
    }
  }
}


