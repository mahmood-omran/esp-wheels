// ESP Wheels - 4WD robot car, serial-controlled
// ESP32 dev board + dual H-bridge motor driver (L298N style)
// Commands over Serial @9600: F forward, B backward, R right, L left, S stop

#define SPEED_L 25
#define SPEED_R 23
#define IN1 26
#define IN2 27
#define IN3 18
#define IN4 19

char cmd;

void setup()
{
    Serial.begin(9600);

    pinMode(SPEED_L, OUTPUT);
    pinMode(SPEED_R, OUTPUT);

    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);

    stopMotors();
}

void forward()
{
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

    analogWrite(SPEED_L, 150);
    analogWrite(SPEED_R, 150);
}

void backward()
{
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);

    analogWrite(SPEED_L, 150);
    analogWrite(SPEED_R, 150);
}

// Pivot right: left wheels forward, right wheels held still
void turnRight()
{
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

    analogWrite(SPEED_L, 150);
    analogWrite(SPEED_R, 0);
}

// Pivot left: right wheels forward, left wheels held still
void turnLeft()
{
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

    analogWrite(SPEED_L, 0);
    analogWrite(SPEED_R, 150);
}

void stopMotors()
{
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

    analogWrite(SPEED_L, 0);
    analogWrite(SPEED_R, 0);
}

void loop()
{
    if (Serial.available() > 0)
    {
        cmd = Serial.read();

        switch (cmd)
        {
            case 'F': forward();  break;
            case 'B': backward(); break;
            case 'R': turnRight(); break;
            case 'L': turnLeft();  break;
            case 'S': stopMotors(); break;
        }
    }
}
