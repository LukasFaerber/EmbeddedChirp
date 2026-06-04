// declare variables
int SensorValue;
int sensor = 2;
int buzzer = 8;

void chirp(int f1, int f2, int duration)
{
  int steps = 20;
  for (int i = 0; i < steps; i++)
  {
    int freq = map(i, 0, steps - 1, f1, f2);
    tone(buzzer, freq);
    delay(duration / steps);
  }
  noTone(buzzer);
}

void setup()
{
  // put your setup code here, to run once:
  pinMode(sensor, INPUT);
  pinMode(buzzer, OUTPUT);
  // start the serial monitor
  Serial.begin(9600);
}

void loop()
{
  // put your main code here, to run repeatedly:
  SensorValue = digitalRead(2);
  // print to serial monitor
  Serial.println(SensorValue);
  
  // activate noise
  if (SensorValue == HIGH)
  {
  //   digitalWrite(8, HIGH);
     for (int i = 0; i < 12; i++)
     {
      // Schneller Aufwärtssweep
      chirp(2500, 4500, 120);
      delay(random(30, 100));

      // Kurzer Abwärtssweep
      chirp(4200, 2800, 80);
      delay(random(50, 200));

      // Zusätzlicher kurzer Ton
      tone(buzzer, random(3000, 5000), random(30, 70));
      delay(random(60, 120));
      noTone(buzzer);

      delay(random(200, 500));
    }
  }
  else
  {
    digitalWrite(buzzer, LOW);
  }


  delay(200);
}
