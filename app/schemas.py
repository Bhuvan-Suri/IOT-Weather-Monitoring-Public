from pydantic import BaseModel
from pydantic import Field
import uuid
from datetime import datetime

#Expected JSON format for incoming data:
class WeatherStationData(BaseModel):

    #expected data format (optional so that stations without temperature/humidity can still upload)
    AQI: float | None = None
    pm2p5: float | None = None
    pm10p0: float | None = None
    humidity: float | None = None
    temperature: float | None = None

    #requred time and clientID fields
    time: datetime
    devID: str
    secKey: str

    #Automatically creating a UUID for each piece of data
    id: uuid.UUID = Field(default_factory=uuid.uuid4, alias="_id")

    model_config = {
        "populate_by_name": True
    }
