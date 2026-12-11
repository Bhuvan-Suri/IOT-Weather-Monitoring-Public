import json
import boto3
import os
from datetime import datetime, timezone

sqs = boto3.client('sqs')

QUEUE_URL = "https://sqs.us-east-2.amazonaws.com/072951075189/TelemetryQueue-standard"

def lambda_handler(event, context):
    try:
        #Gets the body of the message then converets to JSON
        body = event.get("body", "")
        body = json.loads(body)

        #Sending response to sqs queue
        response = sqs.send_message(
            QueueUrl=QUEUE_URL,
            MessageBody=json.dumps(body)
        )

        #Returning message ID and succssful status code
        return {
            "statusCode": 200,
            "body": "Message ID:"+response.get("MessageId")
        }
    except Exception as e:

        #If there is an error returning the error and an error code
        print("Error handling payload:", str(e))
        return {
            "statusCode": 400,
            "body": "Error: " + str(e)
        }