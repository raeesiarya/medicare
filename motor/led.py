import RPi.GPIO as GPIO  # Imports the standard Raspberry Pi GPIO library
from time import sleep
from rpi_ws281x import *
import argparse

GPIO.setmode(GPIO.BCM)

LED_COUNT      = 10     # Number of LED pixels.
LED_PIN        = 13      # GPIO pin connected to the pixels
#LED_PIN        = 10      # GPIO pin connected to the pixels (10 uses SPI /dev/spidev0.0).
LED_FREQ_HZ    = 800000  # LED signal frequency in hertz (usually 800khz)
LED_DMA        = 10      # DMA channel to use for generating a signal (try 10)
LED_BRIGHTNESS = 255      # Set to 0 for darkest and 255 for brightest
LED_INVERT     = False   # True to invert the signal (when using NPN transistor level shift)
LED_CHANNEL    = 1       # set to '1' for GPIOs 13, 19, 41, 45 or 53

parser = argparse.ArgumentParser()
parser.add_argument('-c', '--clear', action='store_true', help='clear the display on exit')
args = parser.parse_args()

# Create NeoPixel object with appropriate configuration.
strip = Adafruit_NeoPixel(LED_COUNT, LED_PIN, LED_FREQ_HZ, LED_DMA, LED_INVERT, LED_BRIGHTNESS, LED_CHANNEL)
# Intialize the library (must be called once before other functions).
strip.begin()

print ('Press Ctrl-C to quit.')
if not args.clear:
    print('Use "-c" argument to clear LEDs on exit')


while True:
    strip.setPixelColor(4, Color(255,0,0))
    sleep(1)
    strip.setPixelColor(2, Color(0,255,0))
    sleep(1)
    strip.setPixelColor(7, Color(0,0,255))