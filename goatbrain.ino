#include <WiFi.h>
#include <Adafruit_NeoPixel.h>  // Include the NeoPixel library
#include <Adafruit_MotorShield.h>

// Create the motor shield object with the default I2C address
Adafruit_MotorShield AFMS = Adafruit_MotorShield(); 

// Set up motor ports
Adafruit_DCMotor *propellor1 = AFMS.getMotor(2);
Adafruit_DCMotor *propellor2 = AFMS.getMotor(1);
Adafruit_DCMotor *spoon = AFMS.getMotor(3);

const char *ssid = "GOATBOATER";  // Set your ESP32 AP SSID MUST BE AT LEAST 8 CHARACTERS
const char *password = "HenryIsCool";   // Set your ESP32 AP password MUST BE AT LEAST 8 CHARACTERS

WiFiServer server(8080);  // Create a server listening on port 8080

// NeoPixel setup
#define PIN_NEOPIXEL 0  // The pin the NeoPixel is connected to (pin 0)
#define NUMPIXELS 1     // Number of NeoPixels (just one in this case)
Adafruit_NeoPixel strip(NUMPIXELS, PIN_NEOPIXEL, NEO_GRB + NEO_KHZ800);

// Status LED setup
int led = LED_BUILTIN;

void setup() {
  Serial.begin(115200);
  
  // Initialize Motor Shield before setting motors
  if (!AFMS.begin()) {
    Serial.println("Motor Shield not found!");
    while (1);  // Halt execution
  }
  Serial.println("Motor Shield initialized.");

  // Set up WiFi
  Serial.println("Setting up WiFi...");
  WiFi.softAP(ssid, password);  // Start the ESP32 as an Access Point
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());  // Print the IP address
  
  // Initialize the NeoPixel
  strip.begin();
  strip.show();  // Initialize the pixels to "off"
  digitalWrite(NEOPIXEL_I2C_POWER, HIGH); // turn on NeoPixel
  strip.setPixelColor(0, strip.Color(100, 100, 100));

  // Start the server
  server.begin();
  Serial.println("Server started. Waiting for connections...");

  // turn on motors
  propellor1->setSpeed(0);
  propellor1->run(RELEASE);
  propellor2->setSpeed(0);
  propellor2->run(RELEASE);
  spoon->setSpeed(0);
  spoon->run(RELEASE);

  pinMode(led, OUTPUT); // turn on status light
  digitalWrite(led, HIGH);
}

// Function to process the received command
void processCommand(String command) {
  char letters[3];  // Two-letter command + null terminator
  int x = 0;
  int y = 0;

  // Parse the input string
  if (sscanf(command.c_str(), "%2s %d %d", letters, &x, &y) == 3) {
    Serial.print("Parsed Command: ");
    Serial.print(letters);
    Serial.print(" | X: ");
    Serial.print(x);
    Serial.print(" | Y: ");
    Serial.println(y);

    // Handle specific commands
    if (strcmp(letters, "MT") == 0) { // MOVE command
      // Set NeoPixel to range of colors
      strip.setPixelColor(0, strip.Color(x, y, 100));
      strip.show();
      
      int scale = (abs(y)*200*0.01);

      // Set Motor Speeds
      if (y > 0){
        propellor1->run(FORWARD);
        propellor2->run(FORWARD);
        propellor1->setSpeed(scale + x);
        propellor2->setSpeed(scale - x);
      }
      else {
        //propellor1->run(BACKWARD);
        //propellor2->run(BACKWARD);
        //propellor1->setSpeed(scale - x);
        //propellor2->setSpeed(scale + x);
      }
    } 
    if (strcmp(letters, "ST") == 0) { // STOP command
      // Change NeoPixel Red
      strip.setPixelColor(0, strip.Color(255, 0, 0));  // Red channel
      strip.show();
      Serial.println("Color changed (Red)");

      // Stop Motors
      propellor1->setSpeed(0);
      propellor2->setSpeed(0);
    } 
    // EXAMPLE ADDING FUNCTIONS
    if (strcmp(letters, "SP") == 0) { // FIRE CANNONS command
      // Change Neopixel Blue
      strip.setPixelColor(0, strip.Color(0, 0, 255));  // Red channel
      strip.show();
      Serial.println("Color changed (Red)");

      spoon->setSpeed(255); 
      spoon->run(BACKWARD);
      //spoon->setSpeed(0);
    } 
    else{
      spoon->setSpeed(0);
    }

    //else {
      //Serial.println("Unknown command");
    //}
  } 
  else {
    Serial.print("Invalid command format. Received: '");
    Serial.print(command);
    Serial.println("'");
  }
}


void loop() {
  WiFiClient client = server.available();

  if (client) {
    Serial.println("Client connected");

    while (client.connected()) {  // Keep reading while the client is connected
      if (client.available()) {   // If data is available, read and process it
        String command = client.readStringUntil('\n'); 
        command.trim();

        if (command.length() > 0) {
          Serial.println("Received command: " + command);
          processCommand(command);
        }
      }
      yield();  // Allow background WiFi tasks to run
    }

    Serial.println("Client disconnected");
    // Stop Motors
    propellor1->setSpeed(0);
    propellor2->setSpeed(0);
    client.stop();  // Close connection only when client disconnects
  }

  else { // blink if not connected
    digitalWrite(led, LOW);
    delay(500);
    digitalWrite(led, HIGH);
    delay(500);
  }
}