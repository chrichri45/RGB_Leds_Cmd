//************************************************************************************************
// ********* Programme de gestion de ruban de Leds RGB par WiFi pour ESP32 By Chris ***************
//*************************************************************************************************



#include <WiFi.h>
#include <AsyncTCP.h>            // ESP Async WebServer
#include <ESPAsyncWebServer.h>   // librairie ESP32Async
#include <Adafruit_NeoPixel.h>   // librairie Adafruit_NeoPixel


#define PIN            2                 // Définir le numéro de broche pour la connexion du ruban de Leds
#define NUMPIXELS      300              //  Définir le nombre total de LEDs dans votre bande

const char* ssid = "XXXXXXXXXX";        // Remplacez par le nom de votre réseau WiFi
const char* password = "XXXXXXXXXX";  // Remplacez par le mot de passe de votre réseau WiFi

AsyncWebServer server(80);


//****** Variables RGB 

Adafruit_NeoPixel strip = Adafruit_NeoPixel(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
bool interrupt = false;
uint8_t RGB1_effect = 1;
String RGB1_nb;
uint8_t RGB1_val = 0;


//*******************************************************************************
// ******************************** SETUP ***************************************
//*******************************************************************************

void setup() {

  // Configuration port série
  Serial.begin(115200);
  delay(100);

  WiFi.mode(WIFI_STA);


 /*
  IPAddress local_IP(192, 168, 0, 200);                          // Configuration IP fixe = 200
  IPAddress gateway(192, 168, 0, 254);
  IPAddress subnet(255, 255, 255, 0);
  IPAddress primaryDNS(192, 168, 0, 254); // Ou 8.8.8.8

  if (!WiFi.config(local_IP, gateway, subnet, primaryDNS)) {
    Serial.println("Echec WiFi.config");
  }
  */

  // Connexion au réseau WiFi
  Serial.println();
  Serial.println("Connexion au réseau WiFi");
  WiFi.begin(ssid, password);

 int i = 0;
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(F("."));
    i++;
    if (i > 15) reboot();
  }

  Serial.println("");
  Serial.println("WiFi connecté");

  
  Serial.println(WiFi.localIP());

  // Setup RGB leds
  strip.begin();           // Initialiser la bibliothèque NeoPixel
  strip.show();            // Initialiser toutes les LEDs pour être éteintes


  // Interrupt server process  Received RGB EFFECT 1 
  server.on("/RGB1EFFECT", HTTP_GET, [](AsyncWebServerRequest *request){
    Serial.println("RGB1_effect detected");
    RGB1_nb = request->url(); // Récupérer l'URL de la requête
    sscanf(RGB1_nb.c_str(), "/RGB1EFFECT/%d", &RGB1_effect);
    Serial.println(RGB1_effect);
    request->send(200, "text/html","OK");
     //request->client()->close();   
    interrupt = true;
  });
  
  // Interrupt server process  Received RGB1 value for brightness
  server.on("/RGB1val", HTTP_GET, [](AsyncWebServerRequest *request){
    Serial.println("RGB1_val detected");
    RGB1_nb = request->url(); // Récupérer l'URL de la requête
    sscanf(RGB1_nb.c_str(), "/RGB1val/%d", &RGB1_val);
    Serial.println(RGB1_val);
    request->send(200, "text/html","OK");
     //request->client()->close();   
    interrupt = true;
  });

  server.begin();
}



//*******************************************************************************
// ******************************** LOOP ****************************************
//*******************************************************************************

void loop() {

interrupt = false;
if (WiFi.status() != WL_CONNECTED) reboot();

 switch (RGB1_effect)
 {
  case 1 :
    White();
    break;
  case 2 :
    colorWipe();                                        // Balayage de couleur rouge
    break;
  case 3 :
    theaterChase(strip.Color(0, 0, 255), 10);           // Chasse de couleur bleue
    break;
  case 4 :
    rainbow(20);                                        // Arc-en-ciel cyclique
    break;
  case 5 :
    theaterChaseRainbow(10);                            // Chasse arc-en-ciel
    break;
  case 6 :
    meteorRain(strip.Color(255, 0, 0), 10, 30, true, 0); // Pluie de météores rouge
    break;
  case 7 :
     RunningLights(0,0xff,0,50);                         // running Vert
     RunningLights(0xff,0,0,50);                         // running Rouge
     RunningLights(0,0,0xff,50);                         // running Bleu
    break;
  case 8 :
    theaterChaseDual(100, 245,10);                      //  Chasse 2 couleurs
    break;
  case 9 :
    confetti(10, 20);                                   // Confettis multicolores
    break;
  case 10 :
    Sparkle(0,0,255,0) ;                                // mode éclat
    break;
  case 11 :
    warm();                                             //Blanc chaud
    break;
 }
}



/***********************************************************************************/
/**************************** Effets Spéciaux  **********************************/
/***********************************************************************************/

void colorWipe() {
  uint8_t color = 255;
  for(int i=0; i<strip.numPixels(); i++) 
  {
    if (interrupt) return; 
    strip.setPixelColor(i, color,0,0);
    strip.show();
    }
  for(int i=0; i<strip.numPixels(); i++) 
  {
    if (interrupt) return; 
    strip.setPixelColor(i, 0,color,0);
    strip.show();
    }
  for(int i=0; i<strip.numPixels(); i++) 
  {
    if (interrupt) return; 
    strip.setPixelColor(i, 0,0,color);
    strip.show();
    }
}

void theaterChase(uint32_t color, int wait) {
  for(int j=0; j<10; j++) { // Chasser 10 fois
    for(int q=0; q<3; q++) {
      for(int i=0; i<strip.numPixels(); i=i+3) {
        strip.setPixelColor(i+q, color);
      }
      if (interrupt) return; 
      strip.show();
      delay(wait);
      for(int i=0; i<strip.numPixels(); i=i+3) {
        strip.setPixelColor(i+q, 0);
      }
    }
  }
}

void rainbow(int wait) {
  for(int j=0; j<256; j++) {
    for(int i=0; i<strip.numPixels(); i++) {
      strip.setPixelColor(i, Wheel((i+j) & 255));
    }
    if (interrupt) return; 
    strip.show();
    delay(wait);
  }
}

void White() {                                            // Affichage Blanc
  
  for(int i=0; i<strip.numPixels(); i++) {
    strip.setPixelColor(i, RGB1_val, RGB1_val, RGB1_val); // Couleur blanche maximale
  }
  if (interrupt) return; 
  strip.show();                                           // Afficher les couleurs mises à jour sur la bande de LED
  
}


void warm() {                                             // Affichage Blanc chaud
  
  for(int i=0; i<strip.numPixels(); i++) {
    strip.setPixelColor(i, 255, 147, 41);                 // Couleur lumière 27K  
  }
  if (interrupt) return; 
  strip.show();                                           // Afficher les couleurs mises à jour sur la bande de LED
  
}




void Black() {                                             // Affichage tout blanc
 
  for(int i=0; i<strip.numPixels(); i++) {
    strip.setPixelColor(i, 0, 0, 0); // Couleur blanche maximale
  }
  strip.show();                                           // Afficher les couleurs mises à jour sur la bande de LED
  delay(1000);                                            // Attendre 1 seconde
}

void theaterChaseRainbow(int wait) {
  for(int j=0; j<255; j++) {
    if (interrupt) return; 
    for(int q=0; q<3; q++) {
      for(int i=0; i<strip.numPixels(); i=i+3) {
        strip.setPixelColor(i+q, Wheel((i+j) % 255));
      }
      strip.show();
      delay(wait);
      for(int i=0; i<strip.numPixels(); i=i+3) {
        strip.setPixelColor(i+q, 0);
      }
    }
  }
}

void meteorRain(uint32_t color, byte meteorSize, byte meteorTrailDecay, boolean meteorRandomDecay, int wait) {  // Effet de pluie de météores

  for(int i = 0; i < strip.numPixels(); i++) {
    // Fade out
    for(int j = 0; j < strip.numPixels(); j++) {
      if(!meteorRandomDecay || (random(10) > 5)) {
        fadeToBlack(j, meteorTrailDecay);
      }
    }
    // Draw meteor
    for(int j = 0; j < meteorSize; j++) {
      if((i - j < strip.numPixels()) && (i - j >= 0)) {
        strip.setPixelColor(i - j, color);
      }
    }
    strip.show();
    if (interrupt) return; 
    delay(wait);
  }
}


void fadeToBlack(int ledNo, byte fadeValue) {                         // Effet de fondu vers le noir
  uint32_t oldColor = strip.getPixelColor(ledNo);
  uint8_t r = (oldColor & 0x00FF0000UL) >> 16;
  uint8_t g = (oldColor & 0x0000FF00UL) >> 8;
  uint8_t b = (oldColor & 0x000000FFUL);
  
  r = (r <= 10) ? 0 : (int)r - (r * fadeValue / 256);
  g = (g <= 10) ? 0 : (int)g - (g * fadeValue / 256);
  b = (b <= 10) ? 0 : (int)b - (b * fadeValue / 256);
  
  strip.setPixelColor(ledNo, r, g, b);
}


void theaterChaseDual(uint32_t color1, uint32_t color2, int wait) {   // Chasse de couleur en alternance
  for(int j = 0; j < 10; j++) {  // Chasser 10 fois
    for(int q = 0; q < 3; q++) {
      for(int i = 0; i < strip.numPixels(); i = i + 6) {
        strip.setPixelColor(i + q, color1);
        strip.setPixelColor(i + q + 3, color2);
      }
      strip.show();
      delay(wait);
      for(int i = 0; i < strip.numPixels(); i = i + 6) {
        strip.setPixelColor(i + q, 0);
        strip.setPixelColor(i + q + 3, 0);
      }
    }
  }
}

void confetti(byte density, int wait) {
  for(int i = 0; i < strip.numPixels() * density / 100; i++) {
    int pixel = random(strip.numPixels());
    int red = random(255);
    int green = 255;
    int blue = 127;
    if (red < 80 )
    {
      green = 255;
      blue = 0;
    }
    if ((red > 80)&&(red<170) )
    {
      green = 0;
      red = 0;
      blue = 255;
    }
     if (red > 170)
    {
      green = 0;
      blue = 0;
    }
   
    strip.setPixelColor(pixel, red,green,blue);
  }
  strip.show();
  delay(wait);
  for(int i = 0; i < strip.numPixels(); i++) {
    strip.setPixelColor(i, 0);
  }
}

uint32_t Wheel(byte WheelPos) {
  WheelPos = 255 - WheelPos;
  if(WheelPos < 85) {
    return strip.Color(255 - WheelPos * 3, 0, WheelPos * 3);
  }
  if(WheelPos < 170) {
    WheelPos -= 85;
    return strip.Color(0, WheelPos * 3, 255 - WheelPos * 3);
  }
  WheelPos -= 170;
  return strip.Color(WheelPos * 3, 255 - WheelPos * 3, 0);
}

void Sparkle(byte red, byte green, byte blue, int SpeedDelay) {
  while(1)
  {
  if (interrupt) return; 
  int Pixel1 = random(NUMPIXELS);
  int Pixel2 = random(NUMPIXELS);
  int Pixel3 = random(NUMPIXELS);
  int Pixel4 = random(NUMPIXELS);
  int Pixel5 = random(NUMPIXELS);
  int Pixel6 = random(NUMPIXELS);
  int Pixel7 = random(NUMPIXELS);
  int Pixel8 = random(NUMPIXELS);
  strip.setPixelColor(Pixel1,255,255,255);
  strip.setPixelColor(Pixel2,255,255,255);
  strip.setPixelColor(Pixel3,255,255,255);
  strip.setPixelColor(Pixel4,255,255,255);
  strip.setPixelColor(Pixel5,255,255,255);
  strip.setPixelColor(Pixel6,255,255,255);
  strip.setPixelColor(Pixel7,255,255,255);
  strip.setPixelColor(Pixel8,255,255,255);
  strip.show();
  delay(0);
  for (int i = 0; i < NUMPIXELS;i++)
  {
  strip.setPixelColor(i,0,0,0);
  }
  strip.show();
  }
}


void RunningLights(byte red, byte green, byte blue, int WaveDelay) {
  int Position=0;
 
  for(int j=0; j<NUMPIXELS/2; j++)
  {
      Position++; // = 0; //Position + Rate;
      for(int i=0; i<NUMPIXELS; i++) {
        // sine wave, 3 offset waves make a rainbow!
        //float level = sin(i+Position) * 127 + 128;
        //setPixel(i,level,0,0);
        //float level = sin(i+Position) * 127 + 128;
        strip.setPixelColor(i,((sin(i+Position) * 127 + 128)/255)*red,
                   ((sin(i+Position) * 127 + 128)/255)*green,
                   ((sin(i+Position) * 127 + 128)/255)*blue);
      }
     
       strip.show();
       if (interrupt) return; 
      delay(WaveDelay);
  }
}

void reboot() {
  ESP.restart();
  while (1) {};          // et attendre ...
}
