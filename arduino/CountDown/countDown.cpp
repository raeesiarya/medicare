#include <FastLED.h>

CRGB leds[3];

int knapp_Pin1 = 5;//velg pin
int knapp_Pin2 = 18;//velg pin
int knapp_Pin3 = 19;//velg pin
const int Dioder = 13;//velg pin
int Reset_knapp1 = 4;//velg pin
int Reset_knapp2 = 2;// velg pin
int Reset_knapp3 = 15;//velg pin

int start_time1 = 0;
int start_time2 = 0;
int start_time3 = 0;

unsigned long currentMillis = 0;
//unsigned long duration = 259200000; 3-dager
unsigned long duration = 15000; //5 sekunder

void setup() {
  // put your setup code here, to run once:
  pinMode(knapp_Pin1, INPUT); // Initialiserer Knapp_Pin1 som en input pin.
  pinMode(knapp_Pin2, INPUT);
  pinMode(knapp_Pin3, INPUT);

  pinMode(Reset_knapp1, INPUT); 
  pinMode(Reset_knapp2, INPUT);
  pinMode(Reset_knapp3, INPUT);

  FastLED.addLeds<WS2812, Dioder, GRB>(leds,3);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:

  //Registerer når knappen blir trykket ned og setter lyest til grønt.
  if (digitalRead(knapp_Pin1) == HIGH and start_time1 == 0) {
    start_time1 = millis();
    leds[0] = CRGB::Green; FastLED.show();
  }

  if (digitalRead(knapp_Pin2) == HIGH and start_time2 == 0) {
    start_time2 = millis();
    leds[1] = CRGB::Green; FastLED.show();
  }

  if (digitalRead(knapp_Pin3) == HIGH and start_time3 == 0) {
    start_time3 = millis();
    leds[2] = CRGB::Green; FastLED.show();
  }

  //Sjekker om de respektive medikamentene har overgått holdbarheten eller ikke.
  currentMillis = millis();
  //Nummer 1;
  // Sjekk om millis() har rullet over
if (currentMillis < start_time1) {
    // Rullering har skjedd
    //Beregn tiden siden start_time1 ved å legge til den maksimale verdien til unsigned long
    unsigned long elapsedTime = (ULONG_MAX - start_time1) + currentMillis;
    if (elapsedTime >= duration) {
        leds[0] = CRGB::Red; 
        FastLED.show();
    }
} else {
    // Ingen rullering
    if ((currentMillis - start_time1) >= duration and start_time1 > 0) {
        leds[0] = CRGB::Red; 
        FastLED.show();
    }
}

//Nummer 2;
// Sjekk om millis() har rullet over
if (currentMillis < start_time2) {
    // Rullering har skjedd
    // Beregn tiden siden start_time2 ved å legge til den maksimale verdien til unsigned long
    unsigned long elapsedTime = (ULONG_MAX - start_time2) + currentMillis;
    if (elapsedTime >= duration) {
        leds[1] = CRGB::Red; 
        FastLED.show();
    }
} else {
    // Ingen rullering
    if ((currentMillis - start_time2) >= duration and start_time2 > 0) {
        leds[1] = CRGB::Red; 
        FastLED.show();
    }
}

//Nummer 3;
// Sjekk om millis() har rullet over
if (currentMillis < start_time3) {
    // Rullering har skjedd
    // Beregn tiden siden start_time3 ved å legge til den maksimale verdien til unsigned long
    unsigned long elapsedTime = (ULONG_MAX - start_time3) + currentMillis;
    if (elapsedTime >= duration) {
        leds[2] = CRGB::Red; 
        FastLED.show();
    }
} else {
    // Ingen rullering
    if ((currentMillis - start_time3) >= duration and start_time3 > 0) {
        leds[2] = CRGB::Red; 
        FastLED.show();
    }
}

//Endrer gradvis fargen til mer og mer blått etterhvert som den nærmer seg utløpsdato.
  //Nummer 1
    if (start_time1 > millis()){
    unsigned long elapsedTime = (ULONG_MAX - start_time1) + millis();
    if (elapsedTime < duration){
    float proportion = (float)elapsedTime/(float)duration;
    int blueindex = proportion * 255;
    int greenindex = 255 - blueindex;
    leds[0] = CRGB(0,greenindex,blueindex);
    FastLED.show();
    }
    }
    else{
   unsigned long elapsedTime = (millis() - start_time1);
   if (elapsedTime < duration){
   float proportion = (float)elapsedTime/(float)duration;
   int blueindex = proportion * 255;
   int greenindex = 255 - blueindex;
    leds[0] = CRGB(0,greenindex,blueindex);
    FastLED.show();
    }
    }
  //Nummer 2
  if (start_time2 > millis()){
    unsigned long elapsedTime = (ULONG_MAX - start_time2) + millis();
    if (elapsedTime < duration){
    float proportion = (float)elapsedTime/(float)duration;
    int blueindex = proportion * 255;
    int greenindex = 255 - blueindex;
    leds[1] = CRGB(0,greenindex,blueindex);
    FastLED.show();
    }
    }
    else{
   unsigned long elapsedTime = (millis() - start_time2);
   if (elapsedTime < duration){
   float proportion = (float)elapsedTime/(float)duration;
   int blueindex = proportion * 255;
   int greenindex = 255 - blueindex;
    leds[1] = CRGB(0,greenindex,blueindex);
    FastLED.show();
    }
    }
  //Nummer 3
 if (start_time3 > millis()){
    unsigned long elapsedTime = (ULONG_MAX - start_time3) + millis();
    if (elapsedTime < duration){
    float proportion = (float)elapsedTime/(float)duration;
    int blueindex = proportion * 255;
    int greenindex = 255 - blueindex;
    leds[2] = CRGB(0,greenindex,blueindex);
    FastLED.show();
    }
    }
    else{
   unsigned long elapsedTime = (millis() - start_time3);
   if (elapsedTime < duration){
   float proportion = (float)elapsedTime/(float)duration;
   int blueindex = proportion * 255;
   int greenindex = 255 - blueindex;
    leds[2] = CRGB(0,greenindex,blueindex);
    FastLED.show();
    }
    }
 
 //resetter diodene og start time.
 currentMillis = millis();
 
 //Nummer 1;
 // Sjekk om millis() har rullet over
if (currentMillis < start_time1) {
    // Rullering har skjedd
    // Beregn tiden siden start_time1 ved å legge til den maksimale verdien til unsigned long
    unsigned long elapsedTime = (ULONG_MAX - start_time1) + currentMillis;
    if (elapsedTime >= duration and digitalRead(knapp_Pin1)==LOW) {
        leds[0] = CRGB::Black; 
        FastLED.show();
        start_time1 = 0;
    }
} else {
    // Ingen rullering
    if ((currentMillis - start_time1) >= duration and digitalRead(knapp_Pin1)==LOW and start_time1 > 0) {
        leds[0] = CRGB::Black; 
        FastLED.show();
        start_time1 = 0;
    }
}

 //Nummer 2;
 // Sjekk om millis() har rullet over
if (currentMillis < start_time2) {
    // Rullering har skjedd
    // Beregn tiden siden start_time1 ved å legge til den maksimale verdien til unsigned long
    unsigned long elapsedTime = (ULONG_MAX - start_time2) + currentMillis;
    if (elapsedTime >= duration and digitalRead(knapp_Pin2)==LOW) {
        leds[1] = CRGB::Black; 
        FastLED.show();
        start_time2 = 0;
    }
} else {
    // Ingen rullering
    if ((currentMillis - start_time2) >= duration and digitalRead(knapp_Pin2)==LOW and start_time2 > 0) {
        leds[1] = CRGB::Black; 
        FastLED.show();
        start_time2 = 0;
    }
}

  //Nummer 3;
 // Sjekk om millis() har rullet over
if (currentMillis < start_time3) {
    // Rullering har skjedd
    // Beregn tiden siden start_time1 ved å legge til den maksimale verdien til unsigned long
    unsigned long elapsedTime = (ULONG_MAX - start_time3) + currentMillis;
    if (elapsedTime >= duration and digitalRead(knapp_Pin3)==LOW) {
        leds[2] = CRGB::Black; 
        FastLED.show();
        start_time3 = 0;
    }
} else {
    // Ingen rullering
    if ((currentMillis - start_time3) >= duration and digitalRead(knapp_Pin3)==LOW and start_time3 > 0) {
        leds[2] = CRGB::Black; 
        FastLED.show();
        start_time3 = 0;
    }
}

  //Reset dersom man trykker feil:
if (digitalRead(Reset_knapp1) == HIGH){
    leds[0] = CRGB::Black; FastLED.show();
    start_time1 = 0;
  }

if (digitalRead(Reset_knapp2) == HIGH){
    leds[1] = CRGB::Black; FastLED.show();
    start_time2 = 0;
  }

if (digitalRead(Reset_knapp3) == HIGH){
    leds[2] = CRGB::Black; FastLED.show();
    start_time3 = 0;
  }
}