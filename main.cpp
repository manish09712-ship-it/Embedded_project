#include <WiFi.h>
#include <Firebase_ESP_Client.h>

// #define WIFI_SSID "AirFiber-Arya"
// #define WIFI_PASSWORD "81058105"
#define WIFI_SSID "MANBAN"
#define WIFI_PASSWORD "singur123"

#define API_KEY "JJ6Mss0YjrKC9OCKA4kLKv8O6rFW1j4pm8MIx8iq"
#define DATABASE_URL "water-management-f184c-default-rtdb.asia-southeast1.firebasedatabase.app"
// #define DATABASE_URL "https://water-management-f184c-default-rtdb.asia-southeast1.firebasedatabase.app/"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// external interrupt pins
#define FLOW_PIN1 4 
volatile int pulseCount1 = 0;
#define FLOW_PIN2 5 
volatile int pulseCount2 = 0;
#define FLOW_PIN3 18 
volatile int pulseCount3 = 0;
#define FLOW_PIN4 19 
volatile int pulseCount4 = 0;

// analog pins
#define cap1 32
#define cap2 33
#define cap3 34
#define cap4 35
#define cap5 3
#define cap6 39
#define cap7 25
#define cap8 26
#define cap9 27
#define cap10 14
#define cap11 36

// digital pins
#define led 2//wifi connection status led
#define sol1 12//solenoid valve 1
#define sol2 13//solenoid valve 2
#define sol3 15//solenoid valve 3
#define mot 16//pump for water supply

unsigned long lastSend = 0;

void IRAM_ATTR flowISR1()
{
  pulseCount1++; // count pulses
}
void IRAM_ATTR flowISR2()
{
  pulseCount2++; // count pulses
}
void IRAM_ATTR flowISR3()
{
  pulseCount3++; // count pulses
}
void IRAM_ATTR flowISR4()
{
  pulseCount4++; // count pulses
}

void setup()
{
  Serial.begin(115200);

  pinMode(cap1, INPUT);
  pinMode(cap2, INPUT);
  pinMode(cap3, INPUT);
  pinMode(cap4, INPUT);
  pinMode(cap5, INPUT);
  pinMode(cap6, INPUT);
  pinMode(cap7, INPUT);
  pinMode(cap8, INPUT);
  pinMode(cap9, INPUT);
  pinMode(cap10, INPUT);
  pinMode(cap11, INPUT);
  
  pinMode(led, OUTPUT);
  pinMode(sol1, OUTPUT);
  pinMode(sol2, OUTPUT);
  pinMode(sol3, OUTPUT);
  pinMode(mot, OUTPUT);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
    digitalWrite(led, HIGH);
  }

  digitalWrite(mot, LOW);
  digitalWrite(sol1, HIGH);
  digitalWrite(sol2, HIGH);
  digitalWrite(sol3, HIGH);
  Serial.println("\nWiFi connected");

  WiFi.setSleep(false);
  delay(1000);
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  config.signer.test_mode = true;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  pinMode(FLOW_PIN1, INPUT_PULLUP);
  pinMode(FLOW_PIN2, INPUT_PULLUP);
  pinMode(FLOW_PIN3, INPUT_PULLUP);
  pinMode(FLOW_PIN4, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(FLOW_PIN1), flowISR1, RISING);
  attachInterrupt(digitalPinToInterrupt(FLOW_PIN2), flowISR2, RISING);
  attachInterrupt(digitalPinToInterrupt(FLOW_PIN3), flowISR3, RISING);
  attachInterrupt(digitalPinToInterrupt(FLOW_PIN4), flowISR4, RISING);
}

void loop()
{
  //control of pump for water supply
  if (Firebase.RTDB.getBool(&fbdo, "/control/pump")) {
    if (fbdo.boolData() == true) {
      digitalWrite(mot, HIGH);
    } else {
      digitalWrite(mot, LOW);
    }
  }
  
  

  //control of solenoid valves and pump for water supply
  if (Firebase.RTDB.getBool(&fbdo, "/control/sol1")) {
    if (fbdo.boolData() == true) {
      digitalWrite(sol1, LOW);
      digitalWrite(mot, HIGH);
    } else {
      digitalWrite(sol1, HIGH);
      digitalWrite(mot, LOW);
    }
  }
  if (Firebase.RTDB.getBool(&fbdo, "/control/sol2")) {
    if (fbdo.boolData() == true) {
      digitalWrite(sol2, LOW);
      digitalWrite(mot, HIGH);
    } else {
      digitalWrite(sol2, HIGH);
      digitalWrite(mot, LOW);
    }
  }
  if (Firebase.RTDB.getBool(&fbdo, "/control/sol3")) {
    if (fbdo.boolData() == true) {
      digitalWrite(sol3, LOW);
      digitalWrite(mot, HIGH);
    } else {
      digitalWrite(sol3, HIGH);
      digitalWrite(mot, LOW);
    }
  }




  //




  //capacitive sensor readings for leak detection
  int v1_0 = analogRead(cap11);
  int v1 = analogRead(cap1);
  int v2 = analogRead(cap2);
  int v3 = analogRead(cap3);
  int v4 = analogRead(cap4);
  int v5 = analogRead(cap5);
  int v6 = analogRead(cap6);
  int v7 = analogRead(cap7);
  int v8 = analogRead(cap8);
  int v9 = analogRead(cap9);
  int v10 = analogRead(cap10);

  if(v1_0 > 2000){
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz100", 1); //pin 36
  }
  else{
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz100", 0);//pin 36
  }
  if(v1 > 2000){
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz10", 1);//pin 32
  }
  else{
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz10", 0);//pin 32
  }
  if(v2 > 2000){
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz11", 1);//pin 33
  }
  else{
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz11", 0);//pin 33
  }
   if(v3 > 2000){
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz20", 1);//pin 34
  }
  else{
    Firebase.RTDB.setFloat(&fbdo, "/minl/leak20", 0);//pin 34
  }
   if(v4 > 2000){
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz21", 1);//pin 35
  }
  else{
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz21", 0);//pin 35
  }
   if(v5 > 2000){
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz30", 1); //pin 3
  }
  else{
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz30", 0); //pin 3
  }
   if(v6 > 2000){
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz31", 1);//pin 39
  }
  else{
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz31", 0);//pin 39
  }
   if(v7 > 2000){
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz40", 1);//pin 25
  }
  else{
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz40", 0);//pin 25
  }
   if(v8 > 2000){
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz41", 1);//pin 26
  }
  else{
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz41", 0);//pin 26
  }
   if(v9 > 2000){
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz50", 1);//pin 27
  }
  else{
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz50", 0);//pin 27
  }
   if(v10 > 2000){
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz51", 1);//pin 14
  }
  else{
    Firebase.RTDB.setFloat(&fbdo, "/minl/leakz51", 0);//pin 14
  }







  //flow sensor readings for flow rate calculation of larger loss detection
  if (millis() - lastSend >= 1000) // every 1 sec
  {
    lastSend = millis();

    noInterrupts(); // stop interrupt while reading
    int p1 = pulseCount1;
    int p2 = pulseCount2;
    int p3 = pulseCount3;
    int p4 = pulseCount4;

    pulseCount1 = 0;
    pulseCount2 = 0;
    pulseCount3 = 0;
    pulseCount4 = 0;
    interrupts();

    float flowRate1 = p1 / 7.5; // pin 4
    float flowRate2 = p2 / 7.5; // pin 5
    float flowRate3 = p3 / 7.5; // pin 18
    float flowRate4 = p4 / 7.5;// pin 19
    Serial.print("Flow1: ");
    Serial.print(p1);
    Serial.print(" Flow2: ");
    Serial.print(p2);
    Serial.print(" Flow3: ");
    Serial.print(p3);
    Serial.print(" Flow4: ");
    Serial.println(p4);
    Serial.print("Flow Rate: ");
    Firebase.RTDB.setFloat(&fbdo, "/fminl/flow1", p1);
    Firebase.RTDB.setFloat(&fbdo, "/fminl/flow2", p2);
    Firebase.RTDB.setFloat(&fbdo, "/fminl/flow3", p3);
    Firebase.RTDB.setFloat(&fbdo, "/fminl/flow4", p4);
    Firebase.RTDB.setFloat(&fbdo, "/fminl/flow4", p4);
    if(p1>p2){
      
    }

  }
  else{
     Serial.println("Waiting to send data...");
  }

}