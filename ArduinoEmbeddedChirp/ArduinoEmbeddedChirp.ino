#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// Variablen
int SensorValue;
int sensor1 = 2;
int sensor2 = 3;
int busyPin = 4; // BUSY-Pin des DFPlayers
// Anzahl der MP3-Dateien
int numberOfTracks = 5;

// DFPlayer Mini
SoftwareSerial mySoftwareSerial(10, 11); // RX, TX
// Objekt namens myDFPlayer
DFRobotDFPlayerMini myDFPlayer;

// Erkennung, dass DFPlayer ready
bool playerReady = false;
// Flankenerkkenunng Sensor: Nur Änderung wenn Sensor von Low auf High geht
int previousSensorValue = LOW;

void setup()
{
  // Bewegungssensor konfigurieren
  pinMode(sensor1, INPUT);
  pinMode(sensor2, INPUT);
  // Busy Pin konfigurieren
  pinMode(busyPin, INPUT);

  // Serielle Kommunikation starten - Meldungen in Arduino IDE
  // 9600 ist Baudrate
  Serial.begin(9600);

  // Zufallsgenerator für die .mp3's
  randomSeed(analogRead(A0));

  // Komunikation mit DFPlayer starten über Pin 10 un d11
  mySoftwareSerial.begin(9600);
  // 1 Sekunde warten um dem System genug Zeit zum Hochfahren zu geben
  delay(1000);
  // Verbindung zwischen arduino un dDFPlayer wird aufgebaut
  if (myDFPlayer.begin(mySoftwareSerial))
  {
    // In Arduino Serial Monitor entsprechende Nachricht ausgeben
    Serial.println("DFPlayer erfolgreich gestartet!");
    // Lautstärke 0 bis 30
    myDFPlayer.volume(10);
    playerReady = true;
  }
  else
  {
    Serial.println("DFPlayer konnte nicht gestartet werden!");
  }
}

void loop()
{
  // Beide Bewegungsmelder auslesen
  SensorValue = digitalRead(sensor1) || digitalRead(sensor2);

  // Sensorwert im seriellen Monitor anzeigen
  Serial.println(SensorValue);

  // Neue Bewegung erkannt und BusyPin == HIGH (spielt gerade nichts ab)
  if (SensorValue == HIGH && previousSensorValue == LOW && digitalRead(busyPin) == HIGH)
  {
    if (playerReady)
    {
      Serial.println("Bewegung erkannt - MP3 wird abgespielt!");

      // Zufälligen Titel auswählen - Zahl zwischen 1 und 5
      int randomTrack = random(1, numberOfTracks + 1);

      // Ausgabe in Serial Monitor .mp3
      Serial.print("Spiele MP3-Datei Nummer: ");
      Serial.println(randomTrack);

      // Ausgewählten Titel abspielen
      myDFPlayer.playMp3Folder(randomTrack);
    }
  }

  // Aktuellen Sensorwert speichern
  previousSensorValue = SensorValue;

  delay(200);
}
