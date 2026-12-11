from pymongo import MongoClient
from bson.binary import UuidRepresentation
import uuid
from geopy.geocoders import Nominatim

geolocator = Nominatim(user_agent="weatherStationTracker")

#MongoDB uri
uri = "mongodb+srv://Cluster40008:bUd9Qm5nbUFr@cluster40008.nevc0pl.mongodb.net/?appName=Cluster40008"

#Initiating database object and defining specific database and collection
client = MongoClient(uri, uuidRepresentation='standard')
db = client["Devices"]
deviceData = db["DeviceData"]

devID = uuid.uuid4()
devDetails = str(input("Please input device details: "))
secKey = uuid.uuid4()
location = [float(input("Input the latitude: ")), float(input("Input the longitude: "))]
userLocName = str(input("Please enter your location name: "))

existingDevice = deviceData.find_one({'location':location})

locName = geolocator.reverse(f"{location[0]}, {location[1]}")
locName = str(locName)

print("Location is:")
print(locName)

if existingDevice:
    locID = existingDevice['locID']
    locName = existingDevice.get('locName')

if not existingDevice:
    existingDevice = deviceData.find_one({'locName':locName})
    if existingDevice:
        locID = existingDevice['locID']
    else:
        locID = uuid.uuid4()


device = {
    'devID': devID,
    'devDetails':devDetails,
    'secKey': secKey,
    'location': location,
    'locID':locID,
    'locName':locName,
    'userLocName':userLocName
}

print("Generated device ID:")
print(devID)
print("Generated secret key ID:")
print(secKey)
print("Generated/Found location ID:")
print(locID)
print("Location is")
print(locName)

deviceData.insert_one(device)