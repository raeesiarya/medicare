#%%
from __future__ import print_function
import clicksend_client
from clicksend_client import SmsMessage
from clicksend_client.rest import ApiException
import mysql.connector
import time

db_connection = mysql.connector.connect(
  host="localhost",  # for eksempel 'localhost' eller en IP-adresse
  user="root",  # ditt brukernavn for databasen
  password="***REMOVED-DB-PASSWORD***",  # ditt passord for databasen
  database="test"  # navnet på databasen du vil koble til
)

# Configure HTTP basic authorization: BasicAuth
configuration = clicksend_client.Configuration()
configuration.username = 'aryaraeesi'
configuration.password = '***REMOVED-CLICKSEND-KEY***'


# create an instance of the API class
api_instance = clicksend_client.SMSApi(clicksend_client.ApiClient(configuration))


def sendSMS(avgTemperature):
    print("bøg")
    # If you want to explictly set from, add the key _from to the message.
    sms_message = SmsMessage(source="php",
                            body=f"VARSLING. Gjennomsnittstemperaturen de siste 10 minuttene har vært {round(avgTemperature,2)}°C.",
                            to="+4790368159",
                            schedule=1436874701)

    sms_messages = clicksend_client.SmsMessageCollection(messages=[sms_message])

    try:
        # Send sms message(s)
        api_response = api_instance.sms_send_post(sms_messages)
        print(api_response)
    except ApiException as e:
        print("Exception when calling SMSApi->sms_send_post: %s\n" % e)    


cursor = db_connection.cursor()

# SQL-spørring for å hente de siste 100 verdiene
select_query = "SELECT temperatur FROM temperatur ORDER BY id DESC LIMIT 3000;"

constantStart = 0

while True:
    cursor.execute(select_query)
    rows = cursor.fetchall()
    avgTemperature = sum([row[0] for row in rows]) / len(rows)
    print(avgTemperature)

    if avgTemperature > 6 or avgTemperature < 2:
        if constantStart != 1:
            constantStart = 1
            sendSMS(avgTemperature)

    if constantStart == 1:
        time.sleep(3600)
        constantStart = 0


# %%
