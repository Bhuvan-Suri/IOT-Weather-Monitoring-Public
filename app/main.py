from contextlib import asynccontextmanager
from uuid import UUID
from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware
from app.workers import start_workers
from app.database import deviceData, AQI_Data
import os

@asynccontextmanager
async def lifespan(app: FastAPI):
    print("Starting Worker Threads")
    
    #Starting Worker threads with specified thread count/default count (4)
    try:
        worker_env = os.environ.get("WORKER_COUNT", "4")
        start_workers(num_threads=int(worker_env))
    except exception as e:
        start_workers(num_threads=int(4))

    #Indicates shut down
    yield
    print("Workers Shutting Down")

#Starting the app
app = FastAPI(lifespan=lifespan)

app.add_middleware(
    CORSMiddleware,
    allow_origins=[
        "http://localhost:3000",
    ],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

#Function to check wether application is running
@app.get("/")
async def status():
    return "Application Is Running"

@app.get("/location")
async def location():
    cursor = deviceData.find({})
    uniqueLocations = {}
    for doc in cursor:
        item = {
            "location":doc.get("location"), 
            "locID":doc.get("locID"), 
            "locName":doc.get("locName"),
            "latest_aqi": None
        }

        latest_aqi = AQI_Data.find_one(
                {"devID": str(doc.get("devID"))}, 
                sort=[("time", -1)], 
                projection={"_id": False}
            )

        print(f'Device ID: {doc.get("devID")} at location: {doc.get("locName")} giving AQI: {AQI_Data.find_one({"devID":doc.get("devID")})}')

        if latest_aqi:
                del latest_aqi["secKey"]
                del latest_aqi["devID"]
                item["latest_aqi"] = latest_aqi

        if item["locID"] not in uniqueLocations:
            uniqueLocations[item["locID"]] = item

    return list(uniqueLocations.values())
@app.get("/location/{id}")
def getLocationByID(id: UUID):
    devicesAtLocation = []
    cursor = deviceData.find({"locID":id}, {"_id": False})
    for doc in cursor:
        item = {
            "devDetails":doc.get("devDetails"),
            "devID":doc.get("devID"),
            "latest_aqi":None
        }
        latest_aqi = AQI_Data.find_one(
            {"devID": str(doc.get("devID"))}, 
            sort=[("time", -1)], 
            projection={"_id": False}
        )
        if latest_aqi:
            del latest_aqi["secKey"]
            del latest_aqi["devID"]
            item["latest_aqi"] = latest_aqi
        devicesAtLocation.append(item)
    
    doc = deviceData.find_one({"locID":id}, {"_id": False})
    locationDetails = {"location":doc.get("locName"), 
                       "locID":doc.get("locID"), 
                       "locName":doc.get("locName")}
    
    finalDetails = {"devices" : devicesAtLocation, "location" : locationDetails}
    return finalDetails
    
