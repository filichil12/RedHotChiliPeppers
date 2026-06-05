#include <Adafruit_BME280.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <BuzzerPlayer.h>
#include <map>
#include <string>
#define W 128
#define H 128

//Funzioni e Setup
Adafruit_SH1107 display(W,H, &Wire);
Adafruit_BME280 bme;
void caliber();
void readData();
void printData();
void loadingAnimation(int x, int y, int ts);
void scroll();
void musicSelector();
void settingSelector();
const char LA[4] = {'|', '/', '-', '\\'};


// Variabili Globali
const int fr[2] = {32, 33}; 
const int wr = 13;
const std::map<std::string, int> buttons = {{"backward", 4}, {"forward" , 2}, {"enter", 18}, {"exit", 19}};
std::map<std::string, int> datas = {{"light", 0}, {"temp", 0}, {"soilW", 0}, {"airH", 0}, {"pressure" ,0}};
const std::string UM[5] = {"[%]", "[%]", "[kPa]","[%]", "[^C]"};
std::map<std::string, int> minimum = {{"light", 0}, {"temp", 0}, {"soilW", 0}, {"airH", 0}, {"pressure" ,0}};
const int menuOffset = 32;
int raw[2];
int Max[2]= {0, 0};
int Min[2]= {1023, 4095};
int MenuCounter = 0;
int counterLA = 0;
int selectCounter = 0;
bool run = false;
BuzzerPlayer song(25, 26);
bool changing = false;
std::vector<std::string> chiavi = {"light", "temp", "soilW", "airH", "pressure"};


// Main Code Setup
void setup() {
Wire.begin(21,22);
Serial.begin(115200);
delay(2000);

if (!display.begin(0x3C, true)){
  Serial.println("Non Trovato");
  while(1);
 }
if (!bme.begin(0x76)){
  Serial.println("Non l'ho Trovato");
  while(1);

}
//Pulsanti Setup
 for(auto& pair : buttons){
   pinMode(pair.second, INPUT);
 }
//Display Setup
display.setTextWrap(false);
display.clearDisplay();
display.setRotation(0);
display.setTextColor(SH110X_WHITE);
display.setTextSize(1);

}

//Main Code Loop
void loop() {
  display.clearDisplay();
  if(MenuCounter == 0){   //Home Menu
    readData();
    printData();
    scroll();
  }
  else if(MenuCounter == 1){   //Music Menu
    display.setCursor(0, 0);
    display.setTextSize(2);
    display.setTextWrap(true);
    display.print("Music Menu");
    display.setCursor(0, 50);
    display.setTextSize(1);
    display.print("Premi enter per iniziare la musica");
    display.setTextWrap(false);
    if(digitalRead(buttons.at("enter"))){
      musicSelector();
    }
    scroll();
  }
  else if(MenuCounter == 2){    //Setup Menu
    display.setCursor(0, 0);
    display.setTextSize(2);
    display.setTextWrap(true);
    display.print("Menu Setup");
    display.setCursor(0, 50);
    display.setTextSize(1);
    display.print("Premi enter per iniziare la calibrazione");
    display.setTextWrap(false);
    if(digitalRead(buttons.at("enter"))){
      caliber();
    }
    scroll();
  }
  else if(MenuCounter == 3){    //Settings Menu
    display.setCursor(0, 0);
    display.setTextSize(2);
    display.setTextWrap(true);
    display.print("Settings Menu");
    display.setCursor(0, 50);
    display.setTextSize(1);
    display.print("Premi enter per iniziare");
    display.setTextWrap(false);
    if(digitalRead(buttons.at("enter"))){
      settingSelector();
    }
    scroll();

  }
  display.display();
}


void caliber(){
  //0 = photo resistor, 1 = water resistor
  display.setTextWrap(true);
  for(int j= 0; j < 2;j++){
    unsigned long start = millis();
    while (millis() - start < 10000) {
      display.clearDisplay();
      if(j == 0){
	display.setCursor(0, 16);
	display.println("Calibrazione Foto Resistenze");
	display.print( 10 - int((millis() - start)/1000));
	loadingAnimation(50, 49, 3);
	for(int i = 0; i < 2;i++){
	  raw[j] = analogRead(fr[i]);
	  if(raw[j] > Max[j]){
	    Max[j] = raw[j];
	  }
	  if(raw[j] < Min[j]){
	    Min[j] = raw[j];
	  }
	}//for i
      }//if j 0
      else if(j == 1){
	display.setCursor(0, 16);
	display.println("Calibrazione Water Resistenza");
	display.print(10 - int((millis() - start)/1000));
	loadingAnimation(50, 49, 3);
	raw[j] = analogRead(wr);
	if(raw[j] > Max[j]){
	  Max[j] = raw[j];
	}
	if(raw[j] < Min[j]){
	  Min[j] = raw[j];
	} 
      }//else if j 1
      display.display();
    }//while
    display.clearDisplay();
    display.setCursor(0, 50);
    if(j == 0){
      display.print("Finita la calibrazione delle foto resistenze!");
    }
    else if(j == 1){
      display.print("Finita la calibrazione delle water resistor!");
    }
    display.display();
    delay(1500);
  }//for j
  display.setTextWrap(false);
}

void readData(){
  datas["pressure"] = bme.readPressure()/1000;
  datas["temp"] = bme.readTemperature();
  datas["airH"] = bme.readHumidity();
  raw[1] = analogRead(wr);
  datas["soilW"]  = map(raw[1], Max[1], Min[1], 100, 0);
  raw[0] = (analogRead(fr[0]) + analogRead(fr[1]))/2;
  datas["light"]  = map(raw[0], Max[0], Min[0], 0, 100);
  
}
void printData(){
  int i = 0;
  display.setCursor(0, 4);
  display.setTextSize(2);
  display.drawFastHLine(2, 1, 126, SH110X_WHITE);
  display.drawFastHLine(2, 22, 126, SH110X_WHITE);
  display.print("Dati Pianta");
  for(auto& pair: datas){
    display.setTextSize(1);
    display.setCursor(6, menuOffset +(16*i));
    display.print(pair.first.c_str());
    display.print(UM[i].c_str());
    display.print(":  ");
    display.print(pair.second);
    i++;
  }
}
void loadingAnimation(int x, int y, int ts = 1){
  display.setCursor(x, y);
  display.setTextSize(ts);
  display.print(LA[counterLA]);
  counterLA++;
  counterLA = counterLA %4;
  display.setTextSize(1);
}

void scroll(){
  if(digitalRead(buttons.at("forward"))){
    MenuCounter++;
  }
  else  if(digitalRead(buttons.at("backward"))){
    MenuCounter--;
    if(MenuCounter == -1){
      MenuCounter = 3;
    }
  }
  MenuCounter = MenuCounter %4;
  delay(100); 
}

void musicSelector(){
  run = true;
  selectCounter = 0;
  while(run){
    delay(100);
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(2);
    display.setTextWrap(true);
    display.print("Music Menu");

    display.setCursor(0, 50);
    display.setTextSize(1);
    display.println("Per Elisa");

    display.setCursor(0, 66);
    display.println("Notturno Op. 9 No. 2");
    display.setTextWrap(false);


    display.drawFastHLine(0, (selectCounter * 16) + 58, 53 + (selectCounter * 66), SH110X_WHITE);
    if(digitalRead(buttons.at("forward"))){
      selectCounter++;
    }
    else  if(digitalRead(buttons.at("backward"))){
      selectCounter--;
      if(selectCounter == -1){
	selectCounter = 1;
      }
    }
    
    else  if(digitalRead(buttons.at("exit")) and !song.isPlaying()){
      run = false;
    }
    else if(digitalRead(buttons.at("exit")) and song.isPlaying()){
      song.stop();
    }
    // ── Scegli il brano da suonare ───────────────────────────────────
    //   FUR_ELISE     → Für Elise (Beethoven)
    //   NOCTURNE_OP9  → Notturno Op. 9 No. 2 (Chopin)	
    else if(digitalRead(buttons.at("enter")) and !song.isPlaying()){
      if(selectCounter == 0){
	song.play(FUR_ELISE);
      }
      else if(selectCounter == 1){
	song.play(NOCTURNE_OP9);
      }
    }
    selectCounter = selectCounter %2;  
    display.display();
  }
  
}



void settingSelector(){
  run = true;
  while(run){
  selectCounter = 0;
  delay(100);
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(2);
  display.setTextWrap(true);
  display.print("Settings Menu");
  int i = 0;
  for(auto& pair: minimum){
    display.setTextSize(1);
    display.setCursor(6, 50 +(16*i));
    display.print(pair.first.c_str());
    display.print(UM[i].c_str());
    display.print(":  ");
    if(changing and (i == selectCounter)){
      display.print("<");
      display.print(pair.second);
      display.print(">");
    }
    else{
	display.print(pair.second);
      }
    i++;
  }
    
  
  display.setTextWrap(false);

  display.drawFastHLine(0, (selectCounter * 16) + 58, 53 + (selectCounter * 66), SH110X_WHITE);
  
  if(digitalRead(buttons.at("forward"))and !changing){
    if(!changing){
      selectCounter--;
    }
    else if(changing){
      minimum[chiavi[selectCounter]]++;
    }
  }
  else  if(digitalRead(buttons.at("backward"))){
    if(!changing){
      selectCounter--;
      if(selectCounter == -1){
	selectCounter = 1;
      }
    }
    else if(changing){
      minimum[chiavi[selectCounter]]--;
    }
  }
  else if(digitalRead(buttons.at("enter")) and !changing){
    changing = true;
  }
  else if(digitalRead(buttons.at("exit"))){
    if(changing and run){
      changing = false;
    }
    else if(run and !changing){
      run = false;
    }
  }
  selectCounter = selectCounter %5;  
  display.display();
}
}

