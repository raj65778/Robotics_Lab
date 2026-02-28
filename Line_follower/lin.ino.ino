#define enA 5 // Enable1 L293 Pin enA 
#define in1 6 // Motor1 L293 Pin in1 
#define in2 7 // Motor1 L293 Pin in1 
#define in3 9 // Motor2 L293 Pin in1 
#define in4 10 // Motor2 L293 Pin in1 
#define enB 8 // Enable2 L293 Pin enB 
#define R_S 4 // IR sensor Right (active low) 
#define L_S 2 // IR sensor Left (active high)

void setup(){ 
  pinMode(R_S, INPUT); 
  pinMode(L_S, INPUT); 
  pinMode(enA, OUTPUT); 
  pinMode(in1, OUTPUT); 
  pinMode(in2, OUTPUT); 
  pinMode(in3, OUTPUT); 
  pinMode(in4, OUTPUT); 
  pinMode(enB, OUTPUT);
  analogWrite(enA, 100); // Set initial speed to half (128/255)
  analogWrite(enB, 100); // Set initial speed to half (128/255)
  delay(1000);
}

void loop(){ 

    if((digitalRead(R_S) == 1)&&(digitalRead(L_S) == 0)){forward();}   // If Right Sensor is active low and Left Sensor is active high, call forward function
    else if((digitalRead(R_S) == 1)&&(digitalRead(L_S) == 1)){turnRight();} // If Right Sensor is inactive and Left Sensor is active, call turn Right function  
    else if((digitalRead(R_S) == 0)&&(digitalRead(L_S) == 1)){turnLeft();}  // If both sensors are inactive, call turn Left function
    else if((digitalRead(R_S) == 0)&&(digitalRead(L_S) == 0)){Stop();}      // If Right Sensor is inactive and Left Sensor is inactive, call Stop function
}

void forward(){ 
  digitalWrite(in1, HIGH); // Right Motor forward Pin 
  digitalWrite(in2, LOW);  // Right Motor backward Pin 
  digitalWrite(in3, LOW);  // Left Motor backward Pin 
  digitalWrite(in4, HIGH); // Left Motor forward Pin 
}

void turnRight(){ 
  digitalWrite(in1, LOW);  // Right Motor forward Pin 
  digitalWrite(in2, HIGH); // Right Motor backward Pin  
  digitalWrite(in3, LOW);  // Left Motor backward Pin 
  digitalWrite(in4, HIGH); // Left Motor forward Pin 
}

void turnLeft(){ 
  digitalWrite(in1, HIGH); // Right Motor forward Pin 
  digitalWrite(in2, LOW);  // Right Motor backward Pin 
  digitalWrite(in3, HIGH); // Left Motor backward Pin 
  digitalWrite(in4, LOW);  // Left Motor forward Pin 
}

void Stop(){ 
  digitalWrite(in1, LOW); // Right Motor forward Pin 
  digitalWrite(in2, LOW); // Right Motor backward Pin 
  digitalWrite(in3, LOW); // Left Motor backward Pin 
  digitalWrite(in4, LOW); // Left Motor forward Pin 
}
