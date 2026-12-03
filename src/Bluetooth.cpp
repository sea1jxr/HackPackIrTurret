#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE
#include <Dabble.h>

#include <SoftwareSerial.h>

#include "Defines.h"
#include "EvvyMods.h"

SoftwareSerial bluetoothSerial(btrxPin, bttxPin);

void sendBluetoothCommand(const __FlashStringHelper* command)
{
    Serial.print(F("Sending command to Bluetooth module: "));
    Serial.println(command);
    bluetoothSerial.print(command);
    unsigned long startTime = millis();
    Serial.print(F("Received: "));
    while (millis() - startTime < 2000) {
        if (bluetoothSerial.available()) {
            char c = bluetoothSerial.read();
            Serial.write(c);
        }
    }
    Serial.println();
}

void InitializeBluetoothReceiver()
{
    bluetoothSerial.begin(9600); // Default communication rate of the Bluetooth module
    Serial.println(F("Bluetooth module initialized at 9600 baud rate"));
    
    sendBluetoothCommand(F("AT"));
    sendBluetoothCommand(F("AT+NAME=EvvyTurret"));
    sendBluetoothCommand(F("AT+NAME?"));
}



void handleBluetoothCommandIfAny()
{
    //return;

    Dabble.processInput();
    Serial.print(F("KeyPressed: "));
    if (GamePad.isUpPressed())
    {
        Serial.print(F("UP"));
    }

    if (GamePad.isDownPressed())
    {
        Serial.print(F("DOWN"));
    }

    if (GamePad.isLeftPressed())
    {
        Serial.print(F("Left"));
    }

    if (GamePad.isRightPressed())
    {
        Serial.print(F("Right"));
    }

    if (GamePad.isSquarePressed())
    {
        Serial.print(F("Square"));
    }

    if (GamePad.isCirclePressed())
    {
        Serial.print(F("Circle"));
    }

    if (GamePad.isCrossPressed())
    {
        Serial.print(F("Cross"));
    }

    if (GamePad.isTrianglePressed())
    {
        Serial.print(F("Triangle"));
    }

    if (GamePad.isStartPressed())
    {
        Serial.print(F("Start"));
    }

    if (GamePad.isSelectPressed())
    {
        Serial.print(F("Select"));
    }
    Serial.print('\t');

    int a = GamePad.getAngle();
    Serial.print(F("Angle: "));
    Serial.print(a);
    Serial.print('\t');
    int b = GamePad.getRadius();
    Serial.print(F("Radius: "));
    Serial.print(b);
    Serial.print('\t');
    float c = GamePad.getXaxisData();
    Serial.print(F("x_axis: "));
    Serial.print(c);
    Serial.print('\t');
    float d = GamePad.getYaxisData();
    Serial.print(F("y_axis: "));
    Serial.println(d);
    Serial.println();
}
