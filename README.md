# README.md
BMO Robot Code and README

Description:
This robot is intended to aid elementary schools and provide an activity at the end of the day. The main functions are to move/provide entertainment, as well as to ask questions, 5 about chores and 2 self-reflection questions.

Movement: Following Robot
BMO uses an ultrasonic sensor to sense objects in front of it with ultrasonic waves reflecting off surfaces. If it senses an object is 15 cm away or closer, it will move its wheels forward and follow the object. If an object is further than 15 cm away, it will stop the wheels and the robot will enter Searching Mode where it will turn left and right for a fixed amount of time (10 seconds) and if it does not find anything, it will transition into the question mode.

Question Mode / "Exit Ticket!": To be displayed on LCD screen on face of BMO
1. "Packed your backpack?"
2. "Have all belongings?"
3. "Wiped your desk?"
4. "Trash under your desk?"
5. "Know your ride home?"
6. "How was your day?"
7. "How can you improve tmrw?"
To proceed to the next question, the student must wave their hand in front of the sensor for about a second. The robot will then display a Good Job reward message if proceeded. Once the questions finish, it will say All Done and proceed into movement mode again.

Hardware: 
1. Ultrasonic sensor
2. Wiring
3. 4 AA batteries and battery holder
4. H-bridge
5. Arduino
6. 2 Motors and 2 wheels
7. I2C LCD screen

Features:
1. Happy face
2. Movement forward/following movement
3. Searching Mode: Stopping and turning left and right
4. Exit Ticket: 7 questions

Pins:
Trig to D7
ECHO to D8
IN1 to D4
IN2 to D5
IN3 to D9
IN4 to D10
LCD SDA to A4
LCD SCL to A5

Challenges and Improvements:
1. Inconsistent Ultrasonic Sensor Readings - Used sensor averaging instead
2. Needed 2 sensors if left and right turns were to occur because of objects, which is above price budget - Searching function added
3. LCD scrolling because of large questions - Shortened questions
4. 1 9V battery power issues and voltage issues - Used 4 AA batteries instead
