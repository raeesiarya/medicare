# Set up libraries and overall settings
import RPi.GPIO as GPIO  # Imports the standard Raspberry Pi GPIO library
import time
from rpi_ws281x import *
import argparse
from time import sleep   # Imports sleep (aka wait or pause) into the program
import numpy as np
import datetime

GPIO.setmode(GPIO.BCM) # Sets the pin numbering system to use the physical layout (GPIO Number)


BUTTON_COUNT = 10
buttons = np.zeros(BUTTON_COUNT)

buttons[0] = 13 # Pin 11
buttons[1] = 6 # Pin 13
buttons[2] = 9# Pin 19
buttons[3] = 11 # Pin 21
buttons[4] = 27 # Pin 23
buttons[5] = 0 # Pin 27
buttons[6] = 5 # Pin 29
buttons[7] = 19 # Pin 31
buttons[8] = 10 # Pin 33
buttons[9] = 17 # Pin 35


for i in range(BUTTON_COUNT):
    GPIO.setup((int)(buttons[i]), GPIO.IN)



START_TIME = datetime.datetime.now()
# LED strip configuration:
LED_COUNT      = 10     # Number of LED pixels.
LED_PIN        = 12      # GPIO pin connected to the pixels
#LED_PIN        = 10      # GPIO pin connected to the pixels (10 uses SPI /dev/spidev0.0).
LED_FREQ_HZ    = 800000  # LED signal frequency in hertz (usually 800khz)
LED_DMA        = 10      # DMA channel to use for generating a signal (try 10)
LED_BRIGHTNESS = 255      # Set to 0 for darkest and 255 for brightest
LED_INVERT     = False   # True to invert the signal (when using NPN transistor level shift)
LED_CHANNEL    = 0       # set to '1' for GPIOs 13, 19, 41, 45 or 53

channels = np.zeros(LED_COUNT)
for i in range(LED_COUNT):
    channels[i] = i

dates = np.zeros(LED_COUNT)
for i in range(LED_COUNT):
    dates[i] = 999999999999999
dates[0] = 0

def rotate(index, current_position, p):
    print("rotate")
    
    

# Define functions which animate LEDs in various ways.
def colorWipe(strip, color, wait_ms=50):
    """Wipe color across display a pixel at a time."""
    for i in range(strip.numPixels()):
        strip.setPixelColor(i, color)
        strip.show()
        time.sleep(wait_ms/1000.0)

def theaterChase(strip, color, wait_ms=50, iterations=10):
    """Movie theater light style chaser animation."""
    for j in range(iterations):
        for q in range(3):
            for i in range(0, strip.numPixels(), 3):
                strip.setPixelColor(i+q, color)
            strip.show()
            time.sleep(wait_ms/1000.0)
            for i in range(0, strip.numPixels(), 3):
                strip.setPixelColor(i+q, 0)

def wheel(pos):
    """Generate rainbow colors across 0-255 positions."""
    if pos < 85:
        return Color(pos * 3, 255 - pos * 3, 0)
    elif pos < 170:
        pos -= 85
        return Color(255 - pos * 3, 0, pos * 3)
    else:
        pos -= 170
        return Color(0, pos * 3, 255 - pos * 3)

def rainbow(strip, wait_ms=20, iterations=1):
    """Draw rainbow that fades across all pixels at once."""
    for j in range(256*iterations):
        for i in range(strip.numPixels()):
            strip.setPixelColor(i, wheel((i+j) & 255))
        strip.show()
        time.sleep(wait_ms/1000.0)

def rainbowCycle(strip, wait_ms=20, iterations=5):
    """Draw rainbow that uniformly distributes itself across all pixels."""
    for j in range(256*iterations):
        for i in range(strip.numPixels()):
            strip.setPixelColor(i, wheel((int(i * 256 / strip.numPixels()) + j) & 255))
        strip.show()
        time.sleep(wait_ms/1000.0)

def theaterChaseRainbow(strip, wait_ms=50):
    """Rainbow movie theater light style chaser animation."""
    for j in range(256):
        for q in range(3):
            for i in range(0, strip.numPixels(), 3):
                strip.setPixelColor(i+q, wheel((i+j) % 255))
            strip.show()
            time.sleep(wait_ms/1000.0)
            for i in range(0, strip.numPixels(), 3):
                strip.setPixelColor(i+q, 0)

# Main program logic follows:
if __name__ == '__main__':

    MOTOR_PIN = 16

# Set up pin 11 for PWM
    GPIO.setup(MOTOR_PIN,GPIO.OUT)  # Sets up pin 8 to an output (instead of an input)
    p = GPIO.PWM(MOTOR_PIN, 50)     # Sets up pin 8 as a PWM pin
    p.start(0)               # Starts running PWM on the pin and sets it to 0

# Move the servo back and forth

# Clean up everything
                     # At the end of the program, stop the PWM


    # Process arguments
    current_position = 0
    parser = argparse.ArgumentParser()
    parser.add_argument('-c', '--clear', action='store_true', help='clear the display on exit')
    args = parser.parse_args()
    next_expired = 0

    # Create NeoPixel object with appropriate configuration.
    strip = Adafruit_NeoPixel(LED_COUNT, LED_PIN, LED_FREQ_HZ, LED_DMA, LED_INVERT, LED_BRIGHTNESS, LED_CHANNEL)
    # Intialize the library (must be called once before other functions).
    strip.begin()
    colorWipe(strip, Color(0,0,0), 10)

    print ('Press Ctrl-C to quit.')
    if not args.clear:
        print('Use "-c" argument to clear LEDs on exit')

    try:

        while True:
            now = (datetime.datetime.now()-START_TIME).seconds
            
            for i in range(LED_COUNT):
                if(not GPIO.input((int)(buttons[i]))): #button is released
                    strip.setPixelColor(i, Color(0,0,0))
                    print("button is released")
                    continue
                print("button is pressed")
                if(dates[next_expired] > dates[i] or (not GPIO.input((int)(buttons[next_expired])))):
                        next_expired = i
                if(dates[i] > now): #Not expired
                    print("not expired")
                    strip.setPixelColor(i, Color(0,255,0))
                else:
                    print("expired")
                    strip.setPixelColor(i, Color(255,0,0))
            rotate_variable = abs(next_expired-current_position)
            if(next_expired < current_position):
                rotate_variable = 10-current_position+next_expired
            print(current_position)
            strip.show()
            if(now > 10):
                p.ChangeDutyCycle(6)
                sleep(rotate_variable*1.08)
                p.ChangeDutyCycle(0)
                current_position = next_expired
            print ('Color wx`ipe animations.')
            sleep(1)
            

            

    except KeyboardInterrupt:
        if args.clear:
            p.stop()
            GPIO.cleanup()
            colorWipe(strip, Color(0,0,0), 10)

