/***************************************************************************/
// File			  [bluetooth.h]
// Author		  [Erik Kuo]
// Synopsis		[Code for bluetooth communication]
// Functions  [ask_BT, send_msg, send_byte]
// Modify		  [2020/03/27 Erik Kuo]
/***************************************************************************/

/*if you have no idea how to start*/
/*check out what you have learned from week 2*/

#ifndef BLUETOOTH_H_INCLUDED
#define BLUETOOTH_H_INCLUDED

enum BT_CMD {
  NOTHING,FORWARD,RIGHT,LEFT,UTURN, EMGY_STOP=9
  // TODO: add your own command type here
};

/*har ask_BT(){ //python to arduino
    char in;
    if(Serial1.available()>0)
    {
      in = Serial1.read(); // get cmd from Serial1(bluetooth serial)
    }
      #ifdef DEBUG
      Serial.print("cmd : ");
      Serial.println(in);
      #endif
    }
    return in;
}// ask_BT*/

// send msg back through Serial1(bluetooth serial)
void send_msg(char msg) 
{
  Serial1.write(msg);
}// send_msg

// send UID back through Serial1(bluetooth serial)
void send_byte(byte *id, byte& idSize) {  //arduino to python
  if(id!=0){
    for (byte i = 0; i < idSize; i++) {  // Send UID consequently.
      Serial1.write(id[i]);
    }
    #ifdef DEBUG
    Serial.print("Sent id: ");
    for (byte i = 0; i < idSize; i++) {  // Show UID consequently.
      if(id[i]==0){
        Serial.print('0'); Serial.print('0');}
      else if(id[i]<16)
        Serial.print('0');
      Serial.print(id[i], HEX);
    }
    Serial.println();
    #endif
  }
}// send_byte

#endif