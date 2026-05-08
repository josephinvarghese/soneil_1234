/**
Project Name: Soneil Sparkfun
Created By: Jeny Johnson & Josephin Varghese
Created On: August 01, 2025
Last Modified On: August 27, 2025
Modified By: Josephin Varghese
Change Made: Added Command to measure the AC Voltage
**/

#include <PZEM004Tv30.h> //AC Communication Module

#define CS 20                               //Selection Pin
#define DOUT 51                              //MOSI // SDI of Multimeter click is connected to here
#define DIN  50                              //MISO // SDO of Multimeter click is connected to here
#define SCK  52   // PB1  
#define R_REF1 10000.0
#define R_REF2 100.0 
#define R_REF3 470000.0 // Reference resistance value in ohms
#define V_REF 5000.0 // Refence voltage

float vout3, vout_v;
float readvalue3;
float adj_v;
const int relay1 = 46; /// 12V POWER
const int relay2 = 47; /// L2 RESISTANCE RELAY CONTROL
const int relay3 = 45; /// GND RELAY CONTROL
String barcode;

PZEM004Tv30 pzem(Serial2);



void setup() {
  //Serial3.begin(9600); 
  Serial.begin(115200);
  Serial1.begin(115200);
  unsigned long startTime = millis(); // Record the start time
   
  pinMode(relay1, OUTPUT);
  digitalWrite(relay1, HIGH);

  pinMode(relay2, OUTPUT);
  digitalWrite(relay2, HIGH);

  pinMode(relay3, OUTPUT);
  digitalWrite(relay3, HIGH);


    pinMode(2, OUTPUT);
    pinMode(3, OUTPUT);
    pinMode(4, OUTPUT);
    pinMode(5, OUTPUT);
    pinMode(6, OUTPUT);
    pinMode(7, OUTPUT);
    pinMode(8, OUTPUT);
    pinMode(9, OUTPUT);
     pinMode(12, OUTPUT);// rt68 12,13 are the selection of relay 
     pinMode(13, OUTPUT);
    pinMode(30, OUTPUT);
    pinMode(31, OUTPUT);
    pinMode(53, OUTPUT);

    // digitalWrite(30, LOW);                         // A
    // digitalWrite(31, LOW);                         // B
    // digitalWrite(53, LOW);                          // C

   

    digitalWrite(2,HIGH);
    digitalWrite(3,HIGH);
    digitalWrite(4,HIGH);
    digitalWrite(5,HIGH);
    digitalWrite(6, HIGH);
    digitalWrite(7, HIGH);
    digitalWrite(8, HIGH);
    digitalWrite(9, HIGH);
    digitalWrite(12, HIGH);  
    digitalWrite(13, LOW);


    pinMode(CS, OUTPUT);                        // set up multimeter click
    pinMode(DOUT, OUTPUT);
    pinMode(DIN, INPUT);

    pinMode(SCK, OUTPUT);
    digitalWrite(CS,HIGH);
    digitalWrite(DOUT,LOW);
    digitalWrite(SCK,LOW);
   
}

void loop() {

  
  while (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
   
  
      digitalWrite(12, HIGH); 
      digitalWrite(13, LOW);
      delay(10);
  
  if(command == "GON")
  {
  //HIGH ---Start

    digitalWrite(relay3, LOW);
    // Serial.print("POWER ON");
    delay(100);

  }
  
  if(command == "GOFF")
  {
    //LOW ---Stop

    digitalWrite(relay3, HIGH);
    delay(100); 
  }


  if(command == "ON")
  {
  //HIGH ---Start
    digitalWrite(relay1, LOW);
    digitalWrite(relay2, LOW); 
    
    // Serial.print("POWER ON");
    delay(100);

  }
  
  if(command == "OFF")
  {
    //LOW ---Stop
    digitalWrite(relay1, HIGH); 
    digitalWrite(relay2, HIGH);
    delay(100); 
  }
  if (command.startsWith("barcode")) {
     barcode = command.substring(command.indexOf('_')+1);

    Serial.println("received barcode - " + barcode);
  } 

  if(command == "COM40")
  {
    delay(100);
    Serial1.print("clear_SPIFFS_avr_bin_file\r\n"); // Clearing the avr file
    delay(10);
    Serial.println("Cleared");
    delay(3000);
    Serial1.print("avr_update_40_amps\r\n"); //Updating AVR firmware fo board 40
    delay(10);
    Serial.println("Updated");
    delay(12000);
    String code = "set_serial:" + barcode;  // Build the full command string
    Serial1.println(code);   // Send to Serial1
    delay(10);
    Serial.println(code);    // Print to USB serial for debugging
    delay(2000);
    Serial1.print("avr_passcode\r\n	"); //Set the passcode
    delay(10);
    Serial.println("Passcode set");
    delay(4500);
  }


  if(command == "COM48")
  {
     delay(100);
    Serial1.print("clear_SPIFFS_avr_bin_file\r\n"); // Clearing the avr file
    delay(10);
    Serial.println("Cleared");
    delay(3000);
    Serial1.print("avr_update_48_amps\r\n"); //Updating AVR firmware fo board 40
    delay(10);
    Serial.println("Updated");
    delay(12000);
    String code = "set_serial:" + barcode;  // Build the full command string
    Serial1.println(code);   // Send to Serial1
    delay(10);
    Serial.println(code);    // Print to USB serial for debugging
    delay(2000);
    Serial1.print("avr_passcode\r\n	"); //Set the passcode
    delay(10);
    Serial.println("Passcode set");
    delay(4500);

  
  }

  if(command == "COM80")
  {
     delay(100);
    Serial1.print("clear_SPIFFS_avr_bin_file\r\n"); // Clearing the avr file
    delay(10);
    Serial.println("Cleared");
    delay(3000);
    Serial1.print("avr_update_80_amps\r\n"); //Updating AVR firmware fo board 40
    delay(10);
    Serial.println("Updated");
    delay(12000);
    String code = "set_serial:" + barcode;  // Build the full command string
    Serial1.println(code);   // Send to Serial1
    delay(10);
    Serial.println(code);    // Print to USB serial for debugging
    delay(2000);
    Serial1.print("avr_passcode\r\n	"); //Set the passcode
    delay(10);
    Serial.println("Passcode set");
    delay(4500);
  
  }

  if(command == "WiFi")
  {
    delay(100);
   Serial1.print("wifi_config:MSI-Guest;09504004\r\n");  
   Serial.println("WiFi command send ") ;   // forward character directly
    delay(500);
  }

  if(command == "reset")
  { delay(100);
    Serial1.print("reset\r\n"); 
    Serial.println("Reset command send ") ; 
  

   delay(500);

  
  }
  if(command == "VOLTAGE")
  {
    
   float voltage = pzem.voltage();

    
    Serial.print(voltage); 
    Serial.println(" V");
  

   delay(500);
  }
  
  if(command == "#01110000")
  {
    digitalWrite(2, command.charAt(1) == '1');  // U1/U2
    digitalWrite(3, command.charAt(2) == '1');
    digitalWrite(4, command.charAt(3) == '1');
    digitalWrite(5, command.charAt(4) == '1');
    digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
    digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
    digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
    digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
    Serial.print("T101:");
    break;
  }
  else   if(command == "#10110000")
  {
    digitalWrite(2, command.charAt(1) == '1');  // U1/U2
    digitalWrite(3, command.charAt(2) == '1');
    digitalWrite(4, command.charAt(3) == '1');
    digitalWrite(5, command.charAt(4) == '1');
    digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
    digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
    digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
    digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
    Serial.print("T102:");
    break;
  }

  else if(command == "#01110001")
  {
    digitalWrite(2, command.charAt(1) == '1');  // U1/U2
    digitalWrite(3, command.charAt(2) == '1');
    digitalWrite(4, command.charAt(3) == '1');
    digitalWrite(5, command.charAt(4) == '1');
    digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
    digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
    digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
    digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
    Serial.print("T103:");
    break;
  }
  else   if(command == "#10110001")
  {

    digitalWrite(2, command.charAt(1) == '1');  // U1/U2
    digitalWrite(3, command.charAt(2) == '1');
    digitalWrite(4, command.charAt(3) == '1');
    digitalWrite(5, command.charAt(4) == '1');
    digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
    digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
    digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
    digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
    Serial.print("T104: ");
    break;

  }

  // else   if(command == "L2ON")
  // { 
      
  // // digitalWrite(relay2, LOW); //L2 ON 
  // // delay(100);

  // String command1 = "#01110000";

  // digitalWrite(2, command1.charAt(1) == '1');  // U1/U2
  // digitalWrite(3, command1.charAt(2) == '1');
  // digitalWrite(4, command1.charAt(3) == '1');
  // digitalWrite(5, command1.charAt(4) == '1');
  // digitalWrite(6, command1.charAt(8) == '1');  // A3 on Un
  // digitalWrite(7, command1.charAt(7) == '1');  // A2 on Un
  // digitalWrite(8, command1.charAt(6) == '1');  // A1 on Un
  // digitalWrite(9, command1.charAt(5) == '1');  // A0 on Un
  // Serial.print("T105:");
  // break;

  // }
  // // else   if(command == "L2OFF")
  // // {

  // // digitalWrite(relay2, HIGH); //L2 OFF
  // // delay(100);
  // // break;

  // // }

else if(command == "#01110010")
{
  digitalWrite(2, command.charAt(1) == '1');  // U1/U2
  digitalWrite(3, command.charAt(2) == '1');
  digitalWrite(4, command.charAt(3) == '1');
  digitalWrite(5, command.charAt(4) == '1');
  digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
  digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
  digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
  digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
  Serial.print("T105: ");
  break;
}
else   if(command == "#10110010")
{
  digitalWrite(2, command.charAt(1) == '1');  // U1/U2
  digitalWrite(3, command.charAt(2) == '1');
  digitalWrite(4, command.charAt(3) == '1');
  digitalWrite(5, command.charAt(4) == '1');
  digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
  digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
  digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
  digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
  Serial.print("T106:");
  break;
}

else if(command == "#01110011")
{
  digitalWrite(2, command.charAt(1) == '1');  // U1/U2
  digitalWrite(3, command.charAt(2) == '1');
  digitalWrite(4, command.charAt(3) == '1');
  digitalWrite(5, command.charAt(4) == '1');
  digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
  digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
  digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
  digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
  Serial.print("T107: ");
  break;
}
else   if(command == "#10110011")
{
  digitalWrite(2, command.charAt(1) == '1');  // U1/U2
        digitalWrite(3, command.charAt(2) == '1');
        digitalWrite(4, command.charAt(3) == '1');
        digitalWrite(5, command.charAt(4) == '1');
        digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
        digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
        digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
          digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
  Serial.print("T108: ");
  break;
}
else if(command == "#01110100")
{
  digitalWrite(2, command.charAt(1) == '1');  // U1/U2
  digitalWrite(3, command.charAt(2) == '1');
  digitalWrite(4, command.charAt(3) == '1');
  digitalWrite(5, command.charAt(4) == '1');
  digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
  digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
  digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
  digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
  Serial.print("T109: ");
  break;
}
else   if(command == "#10110100")
{
  digitalWrite(2, command.charAt(1) == '1');  // U1/U2
  digitalWrite(3, command.charAt(2) == '1');
  digitalWrite(4, command.charAt(3) == '1');
  digitalWrite(5, command.charAt(4) == '1');
  digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
  digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
  digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
  digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
  Serial.print("T110: ");
  break;
}
else if(command == "#01110101")
{
  digitalWrite(2, command.charAt(1) == '1');  // U1/U2
  digitalWrite(3, command.charAt(2) == '1');
  digitalWrite(4, command.charAt(3) == '1');
  digitalWrite(5, command.charAt(4) == '1');
  digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
  digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
  digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
  digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
  Serial.print("T111: ");
  break;
}
else   if(command == "#10110101")
{
  digitalWrite(2, command.charAt(1) == '1');  // U1/U2
  digitalWrite(3, command.charAt(2) == '1');
  digitalWrite(4, command.charAt(3) == '1');
  digitalWrite(5, command.charAt(4) == '1');
  digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
  digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
  digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
  digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
  Serial.print("T112: ");
  break;
}
else   if(command == "#01110110")
{
  digitalWrite(2, command.charAt(1) == '1');  // U1/U2
  digitalWrite(3, command.charAt(2) == '1');
  digitalWrite(4, command.charAt(3) == '1');
  digitalWrite(5, command.charAt(4) == '1');
  digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
  digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
  digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
  digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
  Serial.print("T113: ");
  break;
}
else   if(command == "#10110110")
{
  digitalWrite(2, command.charAt(1) == '1');  // U1/U2
  digitalWrite(3, command.charAt(2) == '1');
  digitalWrite(4, command.charAt(3) == '1');
  digitalWrite(5, command.charAt(4) == '1');
  digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
  digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
  digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
  digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
  Serial.print("T114: ");
  break;
}
else   if(command == "#01110111")
{
  digitalWrite(2, command.charAt(1) == '1');  // U1/U2
  digitalWrite(3, command.charAt(2) == '1');
  digitalWrite(4, command.charAt(3) == '1');
  digitalWrite(5, command.charAt(4) == '1');
  digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
  digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
  digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
  digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
  Serial.print("T115: ");
  break;
}
else   if(command == "#10110111")
{
  digitalWrite(2, command.charAt(1) == '1');  // U1/U2///112345
  digitalWrite(3, command.charAt(2) == '1');
  digitalWrite(4, command.charAt(3) == '1');
  digitalWrite(5, command.charAt(4) == '1');
  digitalWrite(6, command.charAt(8) == '1');  // A3 on Un
  digitalWrite(7, command.charAt(7) == '1');  // A2 on Un
  digitalWrite(8, command.charAt(6) == '1');  // A1 on Un
  digitalWrite(9, command.charAt(5) == '1');  // A0 on Un
  Serial.print("T116: ");
  break;
}

   else if (command == "V"){
//      Serial.print(": ");// CHANGE ACCODRING TO ARDUINO 1,2 3,4
     
      //adj_v = vout_v * (1-0.00026);
      delay(2000);
      float voltage = calculateVoltage(); 
      Serial.print(voltage);
      Serial.println(" V");
      break;
  }
   else if (command == "A"){

      delay(2000);
      float voltage = calculateVoltage(); 
      Serial.print(voltage);
      Serial.println(" A");
      break;    
  }
  else if (command == "RB1"){

      delay(10);
      float res = resistance1();
      float voltage = res * V_REF / 4095.0; 
      float resistance = (R_REF1 * (V_REF / voltage - 1.0)/1000)-2.36 ; // Convert the voltage to resistance in kiloohms
     // Serial.println(resistance);
      if(resistance < 0)
      {
        res = 0.00;
        Serial.print(res);
        Serial.println(" K");
        break;
      }
      else
      {
        Serial.print(resistance);
        Serial.println(" K");
        break;
      }
      
      break;
       
     
  }
  else if (command == "RB"){

      delay(10);
      float res = resistance1();
      float voltage = res * V_REF / 4095.0; 
      float resistance = (R_REF1 * (V_REF / voltage - 1.0)/1000)-2.36 ; // Convert the voltage to resistance in kiloohms
     // Serial.println(resistance);
      if(resistance < 0)
      {
        res = 0.00;
        Serial.print(res);
        Serial.println(" K");
        break;
      }
      else
      {
        Serial.print(resistance);
        Serial.println(" K");
        break;
      }
      
      break;
       
     
  }
  else if (command == "RA"){

      delay(10);
      float res = resistance2();
      float voltage = res * V_REF / 4095.0; 
      float resistance = (R_REF2 * (V_REF / voltage - 1.0)/1000)-2.23 ; // Convert the voltage to resistance in kiloohms
     // Serial.println(resistance);
      if(resistance < 0)
      {
        res = 0.00;
        Serial.print(res);
        Serial.println(" K");
        break;
      }
      else
      {
        Serial.print(resistance);
        Serial.println(" K");
        break;
      }
      
      break;
       
     
  }
  else if (command == "RC"){

      delay(10);
      float res = resistance3();
      float voltage = res * V_REF / 4095.0; 
      float resistance = (R_REF3 * (V_REF / voltage - 1.0)/1000)-2.36 ; // Convert the voltage to resistance in kiloohms
     // Serial.println(resistance);
      if(resistance < 0)
      {
        res = 0.00;
        Serial.print(res);
        Serial.println(" K");
        break;
      }
      else
      {
        Serial.print(resistance);
        Serial.println(" K");
        break;
      }
      
      break;
       
     
  }

 }

 }
 float resistance1()
 {
        
      digitalWrite(12, LOW);
      delay(1);
        //digitalWrite(13, LOW);                          // switch to R meter mode
       // delay(1);
        /* select reference R range */
        digitalWrite(30, LOW);                         // A
        digitalWrite(31, HIGH);                         // B
        digitalWrite(53, LOW);                          // C
        delay(500);
          
        digitalWrite(20, LOW);                          // CS low
       

        uint16_t ret = 0;
        uint8_t write_data = 0x60;
        write_data |= (0x02 << 2);

        for (int i=6;i>=0;i--) {
            digitalWrite(51, write_data & (1 << i));
            digitalWrite(52, HIGH);
            digitalWrite(52, LOW);
        }

        for (int i=11;i>=0;i--) {
            ret += (digitalRead(50) << i);
            digitalWrite(52, HIGH);
            digitalWrite(52, LOW);
        }

        digitalWrite(20, HIGH);                         // CS high
        
        
       // digitalWrite(13, HIGH); 
        // digitalWrite(30, HIGH);                         // A
        // digitalWrite(31, HIGH);                         // B
        // digitalWrite(53, HIGH);                            // switch back to V meter mode
        digitalWrite(2,HIGH);
        digitalWrite(3,HIGH);
        digitalWrite(4,HIGH);
        digitalWrite(5,HIGH);
        digitalWrite(6, HIGH);
        digitalWrite(7, HIGH);
        digitalWrite(8, HIGH);
        digitalWrite(9, HIGH);                        
        digitalWrite(12, HIGH);  // switch back to V meter mode
       return ret;
 }
 float resistance2()
 {
        
      digitalWrite(12, LOW);
      delay(1);
        //digitalWrite(13, LOW);                          // switch to R meter mode
       // delay(1);
        /* select reference R range */
        digitalWrite(30, LOW);                         // A
        digitalWrite(31, LOW);                         // B
        digitalWrite(53, LOW);                          // C
        delay(500);
          
        digitalWrite(20, LOW);                          // CS low
       

        uint16_t ret = 0;
        uint8_t write_data = 0x60;
        write_data |= (0x02 << 2);

        for (int i=6;i>=0;i--) {
            digitalWrite(51, write_data & (1 << i));
            digitalWrite(52, HIGH);
            digitalWrite(52, LOW);
        }

        for (int i=11;i>=0;i--) {
            ret += (digitalRead(50) << i);
            digitalWrite(52, HIGH);
            digitalWrite(52, LOW);
        }

        

        digitalWrite(20, HIGH);                         // CS high
        
        
       // digitalWrite(13, HIGH); 
        // digitalWrite(30, HIGH);                         // A
        // digitalWrite(31, HIGH);                         // B
        // digitalWrite(53, HIGH);                            // switch back to V meter mode
        digitalWrite(2,HIGH);
        digitalWrite(3,HIGH);
        digitalWrite(4,HIGH);
        digitalWrite(5,HIGH);
        digitalWrite(6, HIGH);
        digitalWrite(7, HIGH);
        digitalWrite(8, HIGH);
        digitalWrite(9, HIGH);                        
        digitalWrite(12, HIGH);  // switch back to V meter mode
       return ret;
 }
 float resistance3()
 {
        
      digitalWrite(12, LOW);
      delay(1);
        //digitalWrite(13, LOW);                          // switch to R meter mode
       // delay(1);
        /* select reference R range */
        digitalWrite(30, HIGH);                         // A
        digitalWrite(31, LOW);                         // B
        digitalWrite(53, HIGH);                          // C
        delay(500);
          
        digitalWrite(20, LOW);                          // CS low
       

        uint16_t ret = 0;
        uint8_t write_data = 0x60;
        write_data |= (0x02 << 2);

        for (int i=6;i>=0;i--) {
            digitalWrite(51, write_data & (1 << i));
            digitalWrite(52, HIGH);
            digitalWrite(52, LOW);
        }

        for (int i=11;i>=0;i--) {
            ret += (digitalRead(50) << i);
            digitalWrite(52, HIGH);
            digitalWrite(52, LOW);
        }

        

        digitalWrite(20, HIGH);                         // CS high
        
        
       // digitalWrite(13, HIGH); 
        // digitalWrite(30, HIGH);                         // A
        // digitalWrite(31, HIGH);                         // B
        // digitalWrite(53, HIGH);                            // switch back to V meter mode
        digitalWrite(2,HIGH);
        digitalWrite(3,HIGH);
        digitalWrite(4,HIGH);
        digitalWrite(5,HIGH);
        digitalWrite(6, HIGH);
        digitalWrite(7, HIGH);
        digitalWrite(8, HIGH);
        digitalWrite(9, HIGH);                        
        digitalWrite(12, HIGH);  // switch back to V meter mode
       return ret;
 }
 

 float calculateVoltage() {
  // Your voltage calculation logic goes here
  // For example:
  readvalue3 = read_adc3(1);
  vout3 = readvalue3 * -1;
  vout_v = vout3 / -121;
  adj_v = (vout_v * (1-0.00026)) + 0.08;
  return adj_v;
}

// to calculate the voltage ------
int read_adc3(int channel3){
 int adcvalue3 = -2045;
 byte commandbits3 = B11000000; //command bits - start, mode, chn (3), dont care (3)

 //allow channel selection
 commandbits3|=((channel3-0)<<3);

 digitalWrite(CS,LOW); //Select adc
 // setup bits to be written
 for (int i=7; i>=3; i--){
   digitalWrite(DOUT,commandbits3&1<<i);
   //cycle clock
   
   digitalWrite(SCK,HIGH);
   digitalWrite(SCK,LOW);    
 }

 digitalWrite(SCK,HIGH);    //ignores 2 null bits
 digitalWrite(SCK,LOW);
 
 digitalWrite(SCK,HIGH);  
 digitalWrite(SCK,LOW);

 //read bits from adc
 for (int i=11; i>=0; i--){
   adcvalue3+=digitalRead(DIN)<<i;
   //cycle clock
   
   digitalWrite(SCK,HIGH);
   digitalWrite(SCK,LOW);
 }
 digitalWrite(CS, HIGH); //turn off device
 //digitalWrite(13, HIGH); //turn off device
    digitalWrite(2,HIGH);
    digitalWrite(3,HIGH);
    digitalWrite(4,HIGH);
    digitalWrite(5,HIGH);
    digitalWrite(6, HIGH);
    digitalWrite(7, HIGH);
    digitalWrite(8, HIGH);
    digitalWrite(9, HIGH);

 return adcvalue3;

}
