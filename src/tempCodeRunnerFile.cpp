// #include <Arduino.h>
// #include <main.h>
// void setup()
// {
//   Serial.begin(115200);

//   pinMode(S1_PIN, INPUT);
//   pinMode(S2_PIN, INPUT);
//   pinMode(S3_PIN, INPUT);
//   pinMode(S4_PIN, INPUT);
//   pinMode(S5_PIN, INPUT);

//   Serial.println("5 IR Sensors Test Started");
//   Serial.println("--------------------------------");
// }

// /* ================= LOOP ================= */

// void loop()
// {
//   int s1 = digitalRead(S1_PIN);
//   int s2 = digitalRead(S2_PIN);
//   int s3 = digitalRead(S3_PIN);
//   int s4 = digitalRead(S4_PIN);
//   int s5 = digitalRead(S5_PIN);

//   Serial.print("\r");

//   Serial.print("S1: ");
//   Serial.print(s1);

//   Serial.print(" | S2: ");
//   Serial.print(s2);

//   Serial.print(" | S3: ");
//   Serial.print(s3);

//   Serial.print(" | S4: ");
//   Serial.print(s4);

//   Serial.print(" | S5: ");
//   Serial.print(s5);

//   Serial.print("          ");

//   Serial.flush();

//   delay(100);
// }