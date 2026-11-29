from fastapi import FastAPI, Request
from pydantic import BaseModel, Field
import pandas as pd
import joblib
#api will be using the 1st elec model as of rn but i wanna update this later (model loss is dogshit lol )


#init api
app = FastAPI(title="energy prediction api",description="electricity consumption forecast")
# load trained model o nstart
artifact = joblib.load("models/electricity_model.joblib")
model = artifact["model"] 
features = artifact["features"]

#define of incoming data structure
class electricityinput(BaseModel):
    hourly_readings: list[float] = Field(min_length=24,max_length=24)
    same_hour_yesterday: float
    hour: int = Field(ge=0,le=23)
    day_of_week: int = Field(ge=0,le=6)
    month: int = Field(ge=1,le=12)

#health check endpoint
@app.get("/")
def home():
    return{
        "status": "online",
        "application": "Energypredict"
    }

# prediction endpoijnt
@app.post("/predict")

def predict(data: electricityinput):
    readings = data.hourly_readings
    #feature engineer
    input_data = {
        "current_power": readings[-1],
        "previous_hour_power": readings[-2],
        "same_hour_yesterday": data.same_hour_yesterday,
        "rolling_mean_24h": sum(readings)/ len(readings),
        "hour": data.hour,
        "day_of_week": data.day_of_week,
        "month": data.month
    }
    #create df w correctfeature oredering
    input_df = pd.DataFrame([input_data],columns=features)
    #gen prediction
    prediction = model.predict(input_df)[0]
    
    return{
        "predicted_consumption": round(float(prediction),4),
        "unit": "kw"
    }

@app.post("/debug")
async def debug(request: Request):
    body = await request.body()
    print("Raw body:", body.decode("utf-8"))
    return{
        "received ": body.decode("utf-8")
    }