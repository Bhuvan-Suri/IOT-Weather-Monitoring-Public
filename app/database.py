from pymongo import MongoClient
from bson.binary import UuidRepresentation

#MongoDB uri
uri = "mongodb+srv://Cluster40008:bUd9Qm5nbUFr@cluster40008.nevc0pl.mongodb.net/?appName=Cluster40008"

#Initiating database object and defining specific database and collection for aqi data
client = MongoClient(uri, uuidRepresentation='standard')
weatherDB = client["WeatherData"]
AQI_Data = weatherDB["AQI_Data"]

#Initiating database object and defining specific database and collection for device data
deviceDB = client["Devices"]
deviceData = deviceDB["DeviceData"]
