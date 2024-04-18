import RPi.GPIO as GPIO  # Imports the standard Raspberry Pi GPIO library
import time
import numpy as np

GPIO.setmode(GPIO.BCM)

BUTTON_COUNT = 10
buttons = np.zeros(BUTTON_COUNT)

buttons[0] = 17
buttons[1] = 6

for i in range(BUTTON_COUNT):
    GPIO.setup((int)(buttons[i]), GPIO.IN)

while True:
    if(GPIO.input((int)(buttons[0]))): #button is released
        print("button is released")    
    else:
        print("button is pressed")
		
