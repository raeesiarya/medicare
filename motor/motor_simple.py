import RPi.GPIO as GPIO  # Imports the standard Raspberry Pi GPIO library
from time import sleep

MOTOR_PIN = 12

GPIO.setmode(GPIO.BCM) # Sets the pin numbering system to use the physical layout (Pin number)
GPIO.setup(MOTOR_PIN,GPIO.OUT)  # Sets up pin 8 to an output (instead of an input)
p = GPIO.PWM(MOTOR_PIN, 50)     # Sets up pin 8 as a PWM pin

while True:
    # Set up pin 11 for PWM
    p.start(0)               # Starts running PWM on the pin and sets it to 0

    # Move the servo back and forth
    p.ChangeDutyCycle(3)     # Changes the pulse width to 3 (so moves the servo)
    sleep(3)                 # Wait 1 second
    p.ChangeDutyCycle(12)    # Changes the pulse width to 12 (so moves the servo)
    sleep(3)

    
# Clean up everything
p.stop()      # At the end of the program, stop the PWM
GPIO.cleanup()