from fastapi import FastAPI
from pydantic import BaseModel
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
    current_power: float
    previous_hour_power: float
    same_hour_yesterday: float
    rolling_mean_24h: float

    hour:int
    day_of_week:int
    month:int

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
    #convert data to a dict
    input_data = data.model_dump()
    #create df w correctfeature oredering
    input_df = pd.DataFrame([input_data],columns=features)
    #gen prediction
    prediction = model.predict(input_df)[0]
    
    return{
        "predicted_consumption": round(float(prediction),4),
        "unit": "kw"
    }