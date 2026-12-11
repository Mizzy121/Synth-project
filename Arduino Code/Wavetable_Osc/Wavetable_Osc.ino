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
const int amplitude = 5000; // amplitude of wave 
const int Fs = 48000; // Set sample rate i decided in data sheet
const int TABLESIZE = 1024;  // entries in one wave cycle
const int KnobEvery = 480; // How many samples between each knob read, 480 so audio isn't chocked

//variables
int KnobCounter = 0;
int LastNote1 = -1;
int Knob1;
int Note1; 
int Wave1 = 1;
int Wave2 = 1;
float F1;
float phase1 = 0;
float phaseStep1;
float NoteF1;

int sw1a = 13;  
int sw1b = 12;    
int sw2a= 11;  
int sw2b= 10;
int LastWave1 = -1;
int LastWave2 = -1;

int LastNote2 = -1;
int Knob2;
int Note2; 
float F2;
float phase2 = 0;
float phaseStep2;
float NoteF2;

float waveTables[3][TABLESIZE];

int16_t sample; // current sample value

void setup() {
  pinMode(LED_BUILTIN, OUTPUT); 
  digitalWrite(LED_BUILTIN, 1);
  pinMode(23, OUTPUT);
  digitalWrite(23, HIGH);    //low ripple regulator mode 
  pinMode(sw1a, INPUT_PULLUP);  //sets pins of switch 1
  pinMode(sw1b, INPUT_PULLUP);  
  pinMode(sw2a, INPUT_PULLUP); //sets pins of switch 2
  pinMode(sw2b, INPUT_PULLUP);

  Serial.begin(115200);
  Serial.println("Wavetable oscillator");

  i2s.setBitsPerSample(16);

  //prepare the data
  for (int k = 0; k < TABLESIZE; k++) { 
  //   start         keep going while   after each pass
    waveTables[0][k] = sin(2.0 * PI * k / TABLESIZE);  // one cycle, values from -1 to 1
    waveTables[1][k] = 2.0 * ((float(k) / TABLESIZE) < 0.5) - 1;  
    waveTables[2][k] = 2.0 * k / TABLESIZE - 1.0;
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
  sample = (waveTables[Wave1][idx1] + waveTables[Wave2][idx2]) * amplitude; //read the table and scale it 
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
    int val1 = digitalRead(sw1a); 
    int val2 = digitalRead(sw1b);
    int val3 = digitalRead(sw2a);
    int val4 = digitalRead(sw2b);

    if (val1 == 0 && val2 == 1) {
      Wave1 = 1;
    }

    else if (val1 == 1 && val2 == 1) {
      Wave1 = 0;
    }

    else if (val1 == 1 && val2 == 0) {
      Wave1 = 2;
    }
    else {
      Wave1 = 0;
    }


    if (val3 == 0 && val4 == 1) {
      Wave2 = 1;
    }

    else if (val3 == 1 && val4 == 1) {
      Wave2 = 0;
    }

    else if (val3 == 1 && val4 == 0) {
      Wave2 = 2;
    }
    else {
      Wave2 = 0;
    }

    KnobCounter = 0; //Sets the knob sample counter to 0 

    Knob1 = ad7830.readADCsingle(0, INTERNAL_REF_OFF_ADC_ON); //reads knob1 to channel 0
    Knob2 = ad7830.readADCsingle(1, INTERNAL_REF_OFF_ADC_ON); //reads knob2 to channel 1

    NoteF1 = (60.0/255.0)*Knob1+24; // current note of osc1

    NoteF2 = (60.0/255.0)*Knob2+24; // current note of osc2

    if (fabs(NoteF1 - Note1) > 0.75) {
      Note1 = round(NoteF1);
    }

    if (fabs(NoteF2 - Note2) > 0.75) {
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

   
    if (Wave1 != LastWave1) {
      Serial.print("Oscillator 1 Wave:");
      Serial.println(Wave1); 
      LastWave1 = Wave1;
    }

    if (Wave2 != LastWave2) {
      Serial.print("Oscillator 2 Wave:");
      Serial.println(Wave2);
      LastWave2 = Wave2;
    }
  }
}


