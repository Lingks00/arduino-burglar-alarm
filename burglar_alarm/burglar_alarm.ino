/* Burglar Alarm System 
Detects movement, alerts when triggered, can be armed and disarmed via keypad and displays status on an LCD.
For this project, a motion detector alarm system based on an Arduino Uno was created. 
The system has the following features:
- PIR motion sensor HC-SR501 to detect movement in the proximity of the device.
- LCD display to show alarm state and show input from the keypad.
- Keypad (serial monitor) to arm and disarm the system.
- Alarm with audible alert from an active buzzer and visual alert via a red LED
- System power indicator with a greed LED.

Date:   20/01/2021
Author: Group 3
*/

bool ActivateAlarm = false;     //state of 'activate alarm'
bool AlarmActivated = false;    //state of 'alarm activated' 
bool PassCorrect = false;       //state of 'correct alarm'
bool passChangeMode = false;    //state of 'change password'
bool passChanged = false;       //state of 'changed password'
bool EnterdNewPass = false;     //state of 'new password'
bool FiveMinCountedDown = false; //Check if 5 mins has been counted down
bool CallingPolice =true;
bool NotFiveMin = true;
String Password;                //create string called 'Password'
String CurrentPassword = "1234";//create string called 'CurrentPassword',Default Password
String tempPassword;            //create string called 'temPassword'
String tempPasswordTwo;         //create string called 'tempPasswordTwo'
String input;                   //create string called 'input'
String msg="Enter password:";   //create string message
String msg2="Password is ";     //create string message 
String msg3="Enter again:";     //create string message
int lcdOffMsg = 0;              //condition for off screen
int redled = 13;                //LED on Pin 13, lights up when PIR or ss sensor is triggered
int greenled = 12;              //LED on Pin 12, indicates the alarm system is activated
int buzzer = 3;                 //the pin of the active buzzer
int pirPin1 = 4;                //input for HC-SR501
int pirPin2 = 5;                //input for HC-SR501
int ssPin1 = 10;                //the switch connect to pin 10
int ssPin2 = 11;                //the switch connect to pin 11
int state =LOW;                 //main door pir no trigged
int state1 =LOW;                //other door pirs no trigged
int i=0;                        //create a variable integer called 'i' （for counting 5 times of password entered incorrectly)
int a=0;                        //create a variable integer called 'a'  (for counting 30sec)
int z=0;


#include <LiquidCrystal.h>

// initialize the library with the numbers of the interface pins
// Analog pins can function as digital pins.
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);


void setup()
{
  Serial.begin(9600);        //opens serial port, sets data rate to 9600 bps
  pinMode(redled, OUTPUT);   //initialize the red led pin as output
  pinMode(greenled, OUTPUT); //initialize the green led pin as output
  pinMode(buzzer, OUTPUT);   //initialize the buzzer pin as output 
  lcd.begin(16,2);           //Switch on the LCD screen
}

void loop()
{
  //max 16 words per row(lcd)
   //Alarm in dorment state
  if (!AlarmActivated) {          
    if (lcdOffMsg == 0 ){
      lcd.clear();                //clear the lcd screen
    lcd.setCursor(0, 0);        //top left of lcd
    lcd.print("Change PIN - 0");//show 'Change PIN - 0' on the top left of lcd
    lcd.setCursor(0, 1);        //bottom left of lcd
    lcd.print("Activate - 1");  //show 'Activated - 1' on the bottom left of lcd
      lcdOffMsg = 1;              //Reset to home screen
    }
    
      //Serial monitor change pin condition 0
      if (Serial.available()){
          input = Serial.readString();    
          if (input == "0"){
            
            //refresh and display change pin
              lcd.clear();              //clear the lcd screen
              lcd.setCursor(0,0);       //top left of lcd
              lcd.print("Change PIN");  //show 'Change PIN' on the top left of lcd
              delay(1000);              //wait for 2000ms
           
                passChangeMode = true;    
            while (passChangeMode == true){ // when in change password condition
         
            //Enter old password
            lcd.clear();                //clear the lcd screen
                lcd.setCursor(0,0);         //top left of lcd
                lcd.print("Enter old");     //show 'Enter old' on the top left of lcd
              lcd.setCursor(0,1);         //bottom of the lcd
        lcd.print("Password");      //show 'Password' on the bottom left of lcd
                delay(1000);                //wait for 1000ms
              enterOldPassword();         //call enterOldPassword function
              while (PassCorrect == true){  //when in enter new password condition
                lcd.clear();                //clear the lcd screen
                lcd.setCursor(0,0);         //top left of lcd
                lcd.print("Enter new");     //show 'Enter new' on the top left of lcd
              lcd.setCursor(0,1);         //bottom left of lcd
        lcd.print("Password");      //shoe 'Password' on the bottom left of lcd
                delay(1000);                //wait for 1000ms
                enterNewPassword();         //call enterNewPassword function
              }// If passcorrect 
              
            }//While passChangeMode
            
          }//If input 0
            
        //Serial monitor activate alarm condition 1
         else if (input == "1"){
           AlarmActivated = true; // activate alarm condition
           sixtysecondscountdown();//wait 60s for the user to leave the building
            
           while(AlarmActivated == true){//when activate alarm

            lcd.clear();                 //clear the lcd screen
            lcd.setCursor(0,0);          //top left of lcd
            lcd.print("Alarm Activated");//show 'Alarm Activated' on the top left of lcd           
            digitalWrite(greenled, HIGH);//turn on green led

            
            // turn on sensors
             pinMode(ssPin1, INPUT);  //initialize slide switch sensor 1 as input
         pinMode(ssPin2, INPUT);  //initialize slide switch sensor 2 as input
       pinMode(pirPin1, INPUT); //initialize PIR sensor 1 as input
         pinMode(pirPin2, INPUT); //initialize PIR sensor 2 as input
            
            int pir1 = digitalRead(pirPin1);//create variable which read from the input pirPin1
            int pir2 = digitalRead(pirPin2);//create variable which read from the input pirPin2
            int ss1 = digitalRead(ssPin1);  //create variable which read from the input ssPin1
            int ss2 = digitalRead(ssPin2);  //create variable which read from the input ssPin2
             
            if(pir1 == LOW){                       //when pir1 no trigegd
                digitalRead(pirPin1);              //read the input pirPin1
              Serial.println(pir1);              //print the input pir1 in serial monitor
                delay(100);                        //wait for 100ms
                if(pir2==LOW&&ss1==LOW&&ss2==LOW){ //when pir2,ss1 and ss2 are all not trigged
                  digitalRead(pirPin2);          //read the input pirPin21
                Serial.println(pir2);          //print the input pir2 in serial monitor
                  digitalRead(ssPin1);           //read the input ssPin1
                Serial.println(ss1);           //print the input ss1 in serial monitor 
                  digitalRead(ssPin2);           //read the input ssPin2
                Serial.println(ss2);           //print the input ss2 in serial monitor 
                  delay(100);                    //wait for 100ms
                }
              
              else{                              //when other door pirs are trigged
                state1=HIGH;                   
                  break;                         //exit from the loop
                  }
            }
             else{   
              state=HIGH;                        //when main door pir are trigged          
                
             }
              
                 //main door pir triggered
            //Right PIR
            while(state == HIGH){
  
              Serial.println(msg);         //print 'Enter password' in serial monitor  
              lcd.clear();                 //clear the lcd screen
              lcd.setCursor(0,0);          //top left of lcd
              lcd.print("Enter password"); //show 'Enter password' on the top left of lcd
              lcd.setCursor(0,1);          //bottom left of lcd
              lcd.print("to deactivate");  //show 'to deactivate' on the bottom left of lcd
              delay(100);                  //wait for 100ms
              
              // 30 seconds delay (use as 3 sec to test)             
              for(a=0;a<=30;a++){                  
              if (Serial.available() > 0) {      //when something recevied from serila monitor
                break;                           //exit from the loop
              }
                else{
              delay(100);                        //wait for 100ms
              Serial.println(a);                 //show countdown in serial moniotr
                }
              }
              if(a>=30){                          //after 30s delay
               digitalWrite(redled, HIGH);   //turn on red led
                 digitalWrite(greenled, LOW);  //turn off green led
               tone(buzzer, 1000);           //turn on buzzer 1 KHz
              } 
              
              
              //5 min timer
          FiveMinCountDown();
                     
              if(Serial.available()==0){}      //receive data from serial monitor
                Password =Serial.readString(); //receive password which entered in the serial monitor
              Serial.print(msg2);                   //show the text'Password is' in serial monitor
                Serial.println(Password);      //to view password in serial monitor
                FiveMinCountedDown =false;
                state = LOW;
                //enter password
                passwordenter();               //call function
                break;
              

         }
            }//end of right PIR
            //other sensors triggered          
              if(state1 == HIGH){
                digitalWrite(greenled,LOW);  //turn off green led
                delay(100);                  //wait for 100ms
                digitalWrite(redled, HIGH);  //turn on red led
                delay(100);                  //wait for 100ms
                Serial.println(msg);         //print enter password in serial monitor    
                tone(buzzer, 1000);          //turn on buzzer
        
               //ask user to enter password
                lcd.clear();                 //clear the lcd screen
                lcd.setCursor(0,0);          //top left of lcd
                lcd.print("Enter Password"); //show 'Enter password' on the top left of lcd
                lcd.setCursor(0,1);          //bottom left of lcd
                lcd.print("to deactivate");  //show 'to deactivate' on the bottom left of lcd
                              
                  while (Serial.available()==0){ //receive data from serial monitor
                  }
                  Password =Serial.readString(); //receive password which entered in the serial monitor
                  Serial.print(msg2);            //show the text'Password is' in serial monitor
                  Serial.println(Password);      //to view password in serial monitor
                  //enter password
                  passwordenter();               //call passwordenter function
                  //lcdOffMsg = 0;                  
          }         
        }       
    }
    
   } // alarmActivated=true condition add-on from input 1
  
  }

//enterOldPassword function
void enterOldPassword() {
  if(Serial.available()){ //inside Serial.available
    //Serial monitor check
    Serial.println("Current Password"); //print message in the serial monitor
    Serial.println(CurrentPassword);    //show the current password in the serial monitor
    tempPassword = Serial.readString(); //read tempPassword from serial monitor
    Serial.println("You Entered");      //print message in the serial monitor
    Serial.println(tempPassword);       //show the temp password
    if(tempPassword == CurrentPassword){//when tempPassword and CurrentPassword are the same
          lcd.clear();                  //clear the lcd screen
          lcd.setCursor(0,0);           //top left of lcd
          lcd.print("Password Correct");//print message 'Password Correct' on the top left od lcd
          delay(2000);                  //wait for 2000ms
          PassCorrect = true;           
    }
        else if(tempPassword!=CurrentPassword){ //inside Serial.availible,password wrong
                lcd.clear();                    //clear the lcd
                lcd.setCursor(0,0);             //top left of lcd
                lcd.print("Wrong Password");    //print the message 'Wrong Password' on the top left of lcd
                    lcd.setCursor(0,1);             //bottom left of lcd
            lcd.print("Try again");         //print message 'Try again' on the bottom of lcd
                delay(1000);                    //wait for 1000ms
            } 
    
  }
}// end enterOldPassword

 
  void enterNewPassword(){
    if(Serial.available()){             //when recevied data from the serial monitor
      tempPassword =Serial.readString();//read tempPassword from the serial monitor
      Serial.println("Reading the Enter New Password");//print the message in serial monitor
      Serial.println(tempPassword);     //print tempPassword in the serial monitor
      EnterdNewPass = true;             //EnterNewPass condition
      while(EnterdNewPass == true){ //when in EnterNewPass condition
        lcd.clear();                //clear the lcd screen
        lcd.setCursor(0,0);         //top left of lcd
        lcd.print("Confirm New");   //print 'Comfirm New' on the top left of lcd
        lcd.setCursor(0,1);         //bottom left of lcd
    lcd.print("Password");      //print 'Password' on the bottom left of lcd
        delay(1000);                //wait for 1000ms
        
        if(Serial.available()){                //when recevied data from the serial monitor
          tempPasswordTwo=Serial.readString(); //read tempPassword from the serial monitor
          Serial.println("Confirm the Reading enter New Password");//print the message in serial monitor
          Serial.println(tempPasswordTwo);     //print tempPassword in the serila monitor
          if(tempPasswordTwo == tempPassword){ //tempPassword and tempPasswordTwo is the same
            Serial.println("Setting confirmed pass to current pass");//print the message in serial monitor
            Serial.println(tempPasswordTwo);   //print the tempPasswordTwo in the serial monitor
            CurrentPassword = tempPasswordTwo; 
            lcd.clear();                       //clear the lcd screen
          lcd.setCursor(0,0);                //top left of lcd
          lcd.print("Confirmed New");        //print the message 'Comfirm New' on the top left of lcd
          lcd.setCursor(0,1);                //bottom left of lcd
      lcd.print("Password");             //print the message 'Password' on the bottom left of lcd
          delay(2000);                       //wait for 2000ms
            Serial.println(CurrentPassword);   //print CurrentPassword in the serial monitor     
            EnterdNewPass = false;             //state of 'EnterdNewPass'
            PassCorrect = false;               //state of 'PassCorrect'
            PassCorrect = false;               //state of 'PassCorrect'
            passChangeMode = false;            //state of 'passChangeMode'
      lcdOffMsg = 0; //Reset to home screen
              
          }// Inside tempPassword == tempPasswordTwo
          else if(tempPasswordTwo != tempPassword){
                    lcd.clear();                     //clear the lcd screen
              lcd.setCursor(0,0);              //top left of lcd
              lcd.print("Confirm");            //print the message 'Comfirm' on the top left of lcd
              lcd.setCursor(0,1);              //botttom left of lcd
          lcd.print("Incorrect");          //print the message 'Incorrect' on the bottom left of lcd
              delay(2000);                     //wait for 2000ms
                    lcd.clear();                     //clear the lcd screen
              lcd.setCursor(0,0);              //top left of lcd
              lcd.print("Please Enter");       //print the mes 'Please Enter' on the top left of lcd
              lcd.setCursor(0,1);              //botttom left of lcd
          lcd.print("Again");              //print the meaasge 'Again' on the bottom left of lcd
              delay(2000);                     //wait for 2000ms
              }// comfimred Password incorrect
        }        // Inside Serial.avaiable2
      }          // Inside if EnteredNewPass
    }            // Inside Serial.available
  }              // end enterNewPassword 

                
// 60 seconds countdown
void sixtysecondscountdown(){
    int countdown = 5;                        //set up 60s countdown
             while (countdown != 0){          //start the time
                lcd.clear();                  //clear the lcd screen
                lcd.setCursor(0,0);           //top left of bottom
                lcd.print("Alarm will be");   //show 'Alarm will be' on the top left of lcd
                lcd.setCursor(0,1);           //bottom left of lcd
                lcd.print("activated in   s");//show 'activated in   s' on the bottom left of lcd
                lcd.setCursor(13,1);          //the 13rd character from bottom left of lcd
                lcd.print(countdown);         //show countdown number
                digitalWrite(greenled,HIGH);  //turn on green led
                Serial.println(countdown);    //show countdown number in serial monitot
                countdown--;                  //countdown to 0s
                delay(1000);                  //wait for 1000ms
                }
            
}

// 5 Min countdown (50 seconds for test)
void FiveMinCountDown(){
    for(z;z<=50;z++){
        if(Serial.available()>0){
           break;
         }
           else{
          delay(1000);                        //wait for 1s
          Serial.println(z);                 //show countdown in serial moniotr
           }
    }
      if(z>= 50){
        Serial.println("5 min counted down");                 //show countdown in serial moniotr
        FiveMinCountedDown = true;
      }
          if(FiveMinCountedDown == true){
             callpolice();
          }
}
     
// passwordenter function

void passwordenter(){
//correct password
                   if (Password == CurrentPassword){//when entering correct password
                
                   lcd.clear();                //clear the lcd screen
                   lcd.setCursor(0,0);         //top left of lcd
                   lcd.print("Alarm system");  //show 'Alarm system' on the top left of lcd
                   lcd.setCursor(0,1);         //bottom left of lcd
                   lcd.print("deactivated");   //show 'deactivated' on the bottom left of lcd
                   noTone(buzzer);             //turn off buzzer
                   digitalWrite(redled, LOW);  //turn off red led
                   delay(1000);                //wait for 100ms 
                   lcdOffMsg = 0;              //Reset to home screen
                   AlarmActivated = false;     //state o
                   } 
  
//incorrect password                
                   
                   if (Password != CurrentPassword){           //when entering incorrect psssword
                   
                  lcd.clear();                  //clear the lcd screen
                  lcd.setCursor(0,0);           //top left of lcd
                  lcd.print("Incorrect,please");//show 'Incorrect,please' on the top left of lcd
                  lcd.setCursor(0,1);           //bottom left of lcd
                  lcd.print("try again");       //show 'try again' on the bottom of lcd
                  digitalWrite(greenled, LOW);  //turn off green led
                  delay(100);                   //wait for 100ms
                  digitalWrite(redled, HIGH);   //turn on red led
                  tone(buzzer, 1000);           //turn on buzzer 1KHz
                  delay(100);                   //wait for 100ms
          FiveMinCountDown(); 
                
                   while(i<4){                         //enter password limits to 4 times after emtered password wrongly for the first time
                    while (Serial.available()==0){     //receive data from serial monitor
                    }
                    Password =Serial.readString(); //receive password which entered in the serial monitor
                        Serial.print(msg2);            //show the text'Password is' in serial monitor
                    Serial.println(Password);      //to view password in serial monitor
                   
                     if (Password != CurrentPassword){             //enter incorrect password
                    lcd.clear();                  //clear the lcd screen
                        lcd.setCursor(0,0);           //top left of lcd
                      lcd.print("Incorrect,please");//show 'Incorrect,please' on the top left of lcd
                      lcd.setCursor(0,1);           //bottom left of lcd
                      lcd.print("try again");       //show 'try again' on the bottom of lcd
                      digitalWrite(greenled, LOW);  //turn off green led
                      delay(100);                   //wait for 100ms
                      digitalWrite(redled, HIGH);   //turn on red led
                      delay(100);                   //wait for 100ms
                      i++;                          //reach to limited times
                        //5 min timer
            FiveMinCountDown();
                        }
                     else if (Password == CurrentPassword){//enter password correctly within limited times
                    lcd.clear();                //clear the lcd screen
                    lcd.setCursor(0,0);         //top left of lcd
                    lcd.print("Alarm system");  //show 'Alarm system' on the top left of lcd
                    lcd.setCursor(0,1);         //bottom left of lcd
                    lcd.print("deactivated");   //show 'deactivated' on the bottom of lcd
                    digitalWrite(redled, LOW);  //turn off red led
                        noTone(buzzer);             //turn off buzzer
                        delay(1000);                //wait for 1000ms
                        lcdOffMsg = 0;              //Reset to home screen
                        AlarmActivated = false;     //state o
                      break;                      //exit from the loop
                    }
                    }
                }              
              //if password is entered wrongly five times
                  
                     while(i==4){                   //enter password wrongly over 5 times
                           callpolice();            //call function
                           }
    //while(Serial.available()==0){}        //receive data from serial monitor
                
}

// callpolice function
void callpolice(){
  while(CallingPolice == true){          
        lcd.clear();                   //clear the lcd screen
        lcd.setCursor(0,0);            //top left of lcd
        lcd.print("Keypad is");        //show 'Keypad is' on the top left of lcd
        lcd.setCursor(0,1);            //bottom left of lcd
        lcd.print("locked");           //show 'locked' on the bottom of lcd
        digitalWrite(redled, HIGH);    //turn on red led
        delay(1000);                   //wait for 1000ms
                                          
        lcd.clear();                   //clear the lcd screen
        lcd.setCursor(0,0);            //top left of lcd
        lcd.print("contacting");       //show 'contacting' on the top left od lcd
        lcd.setCursor(0,1);            //bottom left of lcd
        lcd.print("police");           //show 'police'on the bottom left of lcd
        digitalWrite(redled, LOW);     //turn ff red led
        delay(1000);                   //wait for 1000ms
                       
        lcd.clear();                   //clear the lcd screen
        lcd.setCursor(0,0);            //top left of lcd
        lcd.print("enter master PIN"); //show 'enter master PIN' on the top left of lcd 
        digitalWrite(redled, HIGH);    //turn on red led
        delay(1000);                   //wait for 1000ms
                    
  }
}
