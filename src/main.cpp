#include <Arduino.h>
#include <BleGamepad.h>
#include <Bounce2.h>

#define numOfButtons 16

#define Abutton 23
#define Bbutton 22
#define Xbutton 1
#define Ybutton 3

#define LShoulder 21
#define RShoulder 19

#define LTrigger 5
#define RTrigger 17
Bounce triggerdebouncers[2];

#define Start 12
#define Select 13
#define Guide 18

#define dpadup 25
#define dpadright 26
#define dpaddown 27
#define dpadleft 14

Bounce dpaddebouncers[4];
byte dpadpins[4] = {dpadup, dpadright, dpaddown, dpadleft};

#define RStickX 36
#define RStickY 39
#define RStickButton 32
#define LStickX 34
#define LStickY 35
#define LStickButton 33

Bounce debouncers[numOfButtons];

byte buttonPins[numOfButtons] = {Abutton, Bbutton, 0, Xbutton, Ybutton, 0, LShoulder, RShoulder, 0, 0, Select, Start, Guide, LStickButton, RStickButton, 0};
byte physicalButtons[numOfButtons] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};

BleGamepad bleGamepad("Maximillian 01", "Çığ Tokgöz", 100);
BleGamepadConfiguration bleGamepadConfig;

void setup()
{
    for (byte currentPinIndex = 0; currentPinIndex < numOfButtons; currentPinIndex++)
    {
        pinMode(buttonPins[currentPinIndex], INPUT_PULLUP);

        debouncers[currentPinIndex] = Bounce();
        debouncers[currentPinIndex].attach(buttonPins[currentPinIndex]); // After setting up the button, setup the Bounce instance :
        debouncers[currentPinIndex].interval(5);
    }
    for (byte currentPinIndex = 0; currentPinIndex < 4; currentPinIndex++)
    {
        pinMode(dpadpins[currentPinIndex], INPUT_PULLUP);

        dpaddebouncers[currentPinIndex] = Bounce();
        dpaddebouncers[currentPinIndex].attach(dpadpins[currentPinIndex]); // After setting up the button, setup the Bounce instance :
        dpaddebouncers[currentPinIndex].interval(5);
    }
    //Trigger init
    pinMode(LTrigger, INPUT_PULLUP);
    triggerdebouncers[0] = Bounce();
    triggerdebouncers[0].attach(LTrigger);
    triggerdebouncers[0].interval(5);

    pinMode(RTrigger, INPUT_PULLUP);
    triggerdebouncers[1] = Bounce();
    triggerdebouncers[1].attach(RTrigger);
    triggerdebouncers[1].interval(5);
    
    // Some non-Windows operating systems and web based gamepad testers don't like min axis set below 0, so 0 is set by default
    bleGamepadConfig.setAxesMin(0x0000); //needs to be set to 0 for proper registration.
    bleGamepadConfig.setAxesMax(0x7FFF);

    bleGamepadConfig.setButtonCount(numOfButtons);
    bleGamepadConfig.setAutoReport(true);

    bleGamepadConfig.setControllerType(CONTROLLER_TYPE_MULTI_AXIS);
    bleGamepadConfig.setIncludeGyroscope(true);
    bleGamepadConfig.setIncludeAccelerometer(true);

    bleGamepad.begin(&bleGamepadConfig);

    Serial.begin(115200);

}

int LTriggerValue = 0;
int RTriggerValue = 0;

void loop()
{
    if (bleGamepad.isConnected()) {
        bleGamepad.setMotionControls(1, 1, 1, 1, 1, 1);
        // Buttons as listed as declared on constants
        for (byte currentIndex = 0; currentIndex < numOfButtons; currentIndex++)
        {
            debouncers[currentIndex].update();

            if (debouncers[currentIndex].fell())
            {
                bleGamepad.press(physicalButtons[currentIndex]);
            }
            else if (debouncers[currentIndex].rose())
            {
                bleGamepad.release(physicalButtons[currentIndex]);
            }
        }
        // DPad as Hat1
        for(int i=0; i<4; i++){
            dpaddebouncers[i].update();
            
            if (dpaddebouncers[i].fell())
            {
                bleGamepad.setHat1(1 + i * 2);
            }
            else if (dpaddebouncers[i].rose())
            {
                bleGamepad.setHat1(0);
            }
        }
        // Trigger as buttons
        for(int i=0; i<2; i++){
            triggerdebouncers[i].update();

            if (triggerdebouncers[i].fell()) {
                if (i == 0) {
                    LTriggerValue = bleGamepadConfig.getAxesMax();
                }
                else if (i == 1) {
                    RTriggerValue = bleGamepadConfig.getAxesMax();
                }
            }
            else if (triggerdebouncers[i].rose()) {
                if (i == 0) {
                    LTriggerValue = bleGamepadConfig.getAxesMin();
                }
                else if (i == 1) {
                    RTriggerValue = bleGamepadConfig.getAxesMin();
                }
            }
        }
        //RStick Calculation
        int RStickXvalue = analogRead(RStickX);
        int mappedRX = map(RStickXvalue, 0, 4095, bleGamepadConfig.getAxesMin(), bleGamepadConfig.getAxesMax());
        
        int RStickYvalue = analogRead(RStickY);
        int mappedRY = map(RStickYvalue, 0, 4095, bleGamepadConfig.getAxesMin(), bleGamepadConfig.getAxesMax());
        
        //LStick Calculation
        int LStickXvalue = analogRead(LStickX);
        int mappedLX = map(LStickXvalue, 0, 4095, bleGamepadConfig.getAxesMin(), bleGamepadConfig.getAxesMax());
        
        int LStickYvalue = analogRead(LStickY);
        int mappedLY = map(LStickYvalue, 0, 4095, bleGamepadConfig.getAxesMin(), bleGamepadConfig.getAxesMax());
        // Axis left stick x y, left trigger z, right stick x, y, right trigger z, slider 1, slider 2
        bleGamepad.setAxes(mappedLX, mappedLY, LTriggerValue, mappedRX, mappedRY, RTriggerValue, 0, 0);  
        
        delay(1);
    }
}