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
    current_power: float = Field(ge=0)
    previous_hour_power: float = Field(ge=0)
    same_hour_yesterday: float = Field(ge=0)
    rolling_mean_24h: float = Field(ge=0)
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
    input_df = pd.DataFrame([data.model_dump()], columns=features)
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
