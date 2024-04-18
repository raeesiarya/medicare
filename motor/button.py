import RPi.GPIO as GPIO  # Imports the standard Raspberry Pi GPIO library
import time
import numpy as np

GPIO.setmode(GPIO.BOARD)

BUTTON_COUNT = 10
buttons = np.zeros(BUTTON_COUNT)

buttons[0] = 11
buttons[1] = 6

for i in range(BUTTON_COUNT):
    GPIO.setup((int)(buttons[i]), GPIO.IN, pull_up_down=GPIO.PUD_UP)

while True:
    if(GPIO.input((int)(buttons[0]))): #button is released
        print("button is released")    
    else:
        print("button is pressed")
		
