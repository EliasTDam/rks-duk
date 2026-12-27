bool upbutton = 0;
bool downbutton = 0;
bool enterbutton = 0;
bool exitbutton = 0;
bool testbutton = 0;

void setup() {
  Serial.begin(9600);

  // setter opp digital inngang. blir 0 når GND blir tilkoblet.
  pinMode(0, INPUT_PULLUP);
  pinMode(1, INPUT_PULLUP);
  pinMode(2, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  pinMode(4, INPUT_PULLUP);
  // put your setup code here, to run once:

}

void loop() {

  upbutton = !digitalRead(0);
  downbutton = !digitalRead(1);
  enterbutton = !digitalRead(2);
  exitbutton = !digitalRead(3);
  testbutton = !digitalRead(4);

  if (upbutton == 1) {
    Serial.println("UP");
  }
  else if (downbutton == 1) {
    Serial.println("DOWN");
  }
  else if (enterbutton == 1) {
    Serial.println("ENTER");
  }

  // put your main code here, to run repeatedly:

}
