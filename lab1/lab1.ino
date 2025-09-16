int ECHO = 2;
int TRIG = 3;  
int R1 = 4;
int R2 = 5;
int R3 = 6;

double lastTime;
//Moving Average Filter Parameters
const int WINDOW_SIZE = 10;
double buffer[WINDOW_SIZE];
int bufIndex = 0;
double bufSum = 0;
bool bufFilled = false;

void setup(void) {

  pinMode(ECHO, INPUT);
  pinMode(TRIG, OUTPUT);
  pinMode(R1, OUTPUT);
  pinMode(R2, OUTPUT);
  pinMode(R2, OUTPUT);

  digitalWrite(R1, LOW);
  digitalWrite(R2, LOW);
  digitalWrite(R3, LOW);
  Serial.begin(500000);

  Serial.println("Ultrasonic test!");
}

void loop() {
  delay(500);
  digitalWrite(TRIG, LOW);
  delay(0.02);
  digitalWrite(TRIG, HIGH);
  delay(0.01);
  digitalWrite(TRIG, LOW);

  //do measurement
  double ToF = pulseIn(ECHO, HIGH); //[us]
  ToF /= 1e6; //[s]
  double D = ToF / 2 * 343; //[m]
  // Serial.print("Unfiltered Distance: ");
  // Serial.println(D);
  
  //moving average filter using a circular buffer 
  bufSum -= buffer[bufIndex]; //remove the oldest 
  buffer[bufIndex] = D;
  bufSum += D;
  bufIndex = (bufIndex + 1) % WINDOW_SIZE;
  if (!bufFilled && bufIndex == 0) bufFilled = true; 
  double D_avg = bufSum / (bufFilled ? WINDOW_SIZE: bufIndex);
  
  Serial.print("Filtered Distance: ");
  Serial.println(D_avg, 3);
  
  double inches = D_avg * 39.37; //Conversion to inches

  // UI for Distance
  if (inches <= 9){
    digitalWrite(R1, HIGH);
    digitalWrite(R2, LOW);
    digitalWrite(R3, LOW);
  } else if (9 < inches < 19) {
    digitalWrite(R1, HIGH);
    digitalWrite(R2, HIGH);
    digitalWrite(R3, LOW);
  } else if (inches >= 19)  {
    digitalWrite(R1, HIGH);
    digitalWrite(R2, HIGH);
    digitalWrite(R3, HIGH);
  }
}
