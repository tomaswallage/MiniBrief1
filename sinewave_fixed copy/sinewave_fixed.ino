#define MOZZI_CONTROL_RATE 64
#include <Mozzi.h>
#include <Oscil.h>
#include <tables/sin2048_int8.h>

int dial = 0;

Oscil <SIN2048_NUM_CELLS, MOZZI_AUDIO_RATE> aSin(SIN2048_DATA);

void setup(){
  startMozzi();
  pinMode(A1, INPUT);
  Serial.begin(9600);
  // Remove pinMode(3, OUTPUT) - not needed for R4
}

void updateControl(){
  dial = map(analogRead(A1), 0, 1023, 20, 5000); // Higher frequency range
  aSin.setFreq(dial);
  Serial.println(dial);
}

AudioOutput updateAudio(){
  return MonoOutput::from8Bit(aSin.next());
}

void loop(){
  audioHook();
}

