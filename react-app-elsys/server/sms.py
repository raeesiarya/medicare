#%%
from __future__ import print_function
import clicksend_client
from clicksend_client import SmsMessage
from clicksend_client.rest import ApiException
import mysql.connector
import os
import time
from dotenv import load_dotenv

load_dotenv()

db_connection = mysql.connector.connect(
  host=os.getenv("DB_HOST", "localhost"),
  user=os.getenv("DB_USER", "root"),
  password=os.getenv("DB_PASSWORD", ""),
  database=os.getenv("DB_NAME", "test")
)

configuration = clicksend_client.Configuration()
configuration.username = os.getenv("CLICKSEND_USERNAME")
configuration.password = os.getenv("CLICKSEND_API_KEY")


api_instance = clicksend_client.SMSApi(clicksend_client.ApiClient(configuration))


def sendSMS(avgTemperature,number):
    sms_message = SmsMessage(source="php",
                            body=(f"""VARSLING. Gjennomsnittstemperaturen de 
                            siste 10 minuttene har vært {round(avgTemperature,2)}°C."""),
                            to=number,
                            schedule=1436874701)

    sms_messages = clicksend_client.SmsMessageCollection(messages=[sms_message])

    try:
        api_response = api_instance.sms_send_post(sms_messages)
        print(api_response)
    except ApiException as e:
        print("Exception when calling SMSApi->sms_send_post: %s\n" % e)    


cursor = db_connection.cursor()

select_query = "SELECT temperatur FROM temperatur ORDER BY id DESC LIMIT 60;"

constantStart = 0

while True:
    cursor.execute(select_query)
    rows = cursor.fetchall()
    avgTemperature = sum([row[0] for row in rows]) / len(rows)
    print(avgTemperature)

    if avgTemperature > 30 or avgTemperature < 20:
        if constantStart != 1:
            constantStart = 1
            #sendSMS(avgTemperature,"+4790368159")
            #sendSMS(avgTemperature,"+4797703674")

        if constantStart == 1:
            constantStart = 0
            time.sleep(3600)
        


# %%
