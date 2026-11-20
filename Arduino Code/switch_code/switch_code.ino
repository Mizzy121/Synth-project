
int sw1a = 13;  
int sw1b = 12;    
int sw2a= 11;  
int sw2b= 10;     

void setup() {
  Serial.begin(9600);
  pinMode(sw1a,INPUT_PULLUP);  
  pinMode(sw1b, INPUT_PULLUP);  
  pinMode(sw2a, INPUT_PULLUP); 
  pinMode(sw2b, INPUT_PULLUP);   
}

void loop() {
  int val1 = digitalRead(sw1a); 
  int val2 = digitalRead(sw1b);
  int val3 = digitalRead(sw2a);
  int val4 = digitalRead(sw2b); 
  Serial.print("Switch 1:");
  Serial.print(val1);
  Serial.println(val2);
  Serial.print("Switch 2:");
  Serial.print(val3);
  Serial.println(val4);
  delay(2000); s
}
