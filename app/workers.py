from app.schemas import WeatherStationData
from app.database import AQI_Data
import boto3
import json
import threading

#Defining constants for SQS queue
QUEUE_URL = "https://sqs.us-east-2.amazonaws.com/072951075189/TelemetryQueue-standard"
AWS_REGION = "us-east-2"

sqs_client = boto3.client("sqs", region_name=AWS_REGION)

#SQS Listener function
def QueueListener():
    while True:
        
        #Getting the response and ensuring it isnt empty
        response = sqs_client.receive_message(QueueUrl = QUEUE_URL, MaxNumberOfMessages=1, WaitTimeSeconds=20)

        if "Messages" not in response:
            continue

        #Extracting actual response and receipt handle
        message = response["Messages"][0]

        message_body = message["Body"]
        message_receipt = message["ReceiptHandle"]

        #Ensuring the format is correct
        try:
            message_json = json.loads(message_body)
            incoming_data = WeatherStationData(**message_json)
        except Exception as e:
            print("Incoming JSON is in incorrect format")
            print("Message Recieved:")
            print(message_json)
            continue
        
        #Uploading data to mongodb
        db_record = WeatherStationData(**incoming_data.model_dump())
        db_record = db_record.model_dump(by_alias=True)
        AQI_Data.insert_one(db_record)

        #Deleting message from queue
        sqs_client.delete_message(QueueUrl=QUEUE_URL, ReceiptHandle= message_receipt)
        print(f"[{threading.current_thread().name}] Successfully processed packet from client: {incoming_data.clientID}")


#Function for starting the workers
def start_workers(num_threads=4):
    for i in range(num_threads):
        t = threading.Thread(target=QueueListener, daemon=True)
        t.start()


