/*

PROTOCOL:
Use Blue LED to activate Opto in genetically modified larvae
Use Red LED as control.

All chambers start off.
Count 1 second
Turn half the channels on with RED led only
Turn the other half with BLUE led only
Wait 3 minutes
turn all off
Blink indicator leds to show protocol is done.

- Turn half of the chambers with red leds as controls, 
*/

/*
Chamber01: 10,11,12,13
Chamber02: 06,07,08,09
Chamber03: 02,03,04,05
Chamber04: 19,18,16,17
Chamber05: 22,23,24,25
Chamber06: 26,27,28,29
Chamber07: 30,31,32,33
Chamber08: 34,35,36,37
Chamber09: 38,39,40,41
Chamber10: 42,43,44,45
*/


long int timer1 = 0;
long int timer2 = 0;


//next are the pins for each colour. the pin order follows the chamber numbers
int allPinsRed[]  ={10,6,2,19,22,26,30,34,38,42};
int allPinsGreen[]={11,7,3,18,23,27,31,35,39,43};
int allPinsBlue[] ={12,8,4,16,24,28,32,36,40,44};
int allPinsIndi[] ={13,9,5,17,25,29,33,37,41,45};


void setup(){
  // Initialize
  Serial.begin(9600);
  //set all leds to OUTPUT and 0
  for (int i = 0; i < 10; i++) {
    pinMode(allPinsRed[i], OUTPUT);
    pinMode(allPinsGreen[i], OUTPUT);
    pinMode(allPinsBlue[i], OUTPUT);
    pinMode(allPinsIndi[i], OUTPUT);

    digitalWrite(allPinsRed[i], LOW);
    digitalWrite(allPinsGreen[i], LOW);
    digitalWrite(allPinsBlue[i], LOW);
    digitalWrite(allPinsIndi[i], LOW);
  }//end for

}//end setup

void loop(){
  
  //turn all channels to zero

  turn_all_zero();


  //wait for 1 second
  delay(1000);
  Serial.println("start treatment");
  //turn half of the chambers to RED
  //chamber 01
  digitalWrite(10, HIGH);
  //chamber 02
  digitalWrite(6, HIGH);
  //chamber 03
  digitalWrite(2, HIGH);
  //chamber 04
  digitalWrite(19, HIGH);
  //chamber 05
  digitalWrite(22, HIGH);
  //turn half of the chambers to BLUE
  //chamber 06
  digitalWrite(28,HIGH);
  //chamber 07
  digitalWrite(32,HIGH);
  //chamber 08
  digitalWrite(36,HIGH);
  //chamber 09
  digitalWrite(40,HIGH);
  //chamber 10
  digitalWrite(44,HIGH);

  //set all indicators to on
  for (int i=0;i<10;i++){
    digitalWrite(allPinsIndi[i], HIGH);
  }//end for

  //wait 3 minutes
  //
  timer1=millis();
  timer2=millis();
  while (timer2-timer1<1000*60*3){
    timer2=millis();
  }
  Serial.println("end treatment");


//turn off all leds

  turn_all_zero();

// go into infinite loop to stop doing anything else
while(1){
  //blink indicator leds to indicate end
    for (int i=0;i<10;i++){
    digitalWrite(allPinsIndi[i], 0);
  }//end for
  delay(250);
    for (int i=0;i<10;i++){
    digitalWrite(allPinsIndi[i], 1);
  }//end for
  delay(250);
}//end while

}//end loop

void turn_all_zero(){
  for (int i=0;i<10;i++){
    digitalWrite(allPinsRed[i],LOW);
    digitalWrite(allPinsGreen[i],LOW);
    digitalWrite(allPinsBlue[i],LOW);
    digitalWrite(allPinsIndi[i],LOW);
  }//end for
}//end turn_all_zero