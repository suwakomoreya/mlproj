from fastapi import FastAPI
from pydantic import BaseModel
import pandas as pd
import joblib

app1 = FastAPI(title="predict1",description="predictdescr2")
app2 = FastAPI(title="predict2",description="predictsesce3")
artifact = joblib.load("models/electricity_model.joblib")
model = artifact["model"]
features = artifact["features"]
class electricityinput(BaseModel):
    current_power: float
    previous_hour_power: float
    same_hour_yesterday: float
    rolling_mean_24h: float
    hour: int
    day_of_week: int
    month: int
class electricityinput(BaseModel):
    current_power:float
    previous_hour_power:float
    same_hour_yesterday:float
    rolling_mean_24h:float
    hour:int
    day_of_week:int
    month:int

@app2.get("/")
def home():
    return{
        "status":"online",
        "application": "energy predictables"
    }

@app2.post("/predict")
def predict(data: electricityinput):
    input_data = data.model_dump()
    input_df = pd.DataFrame([input_data],columns=features)
    prediction = model.predict(input_df)[0]
    return{
        "predicted_consumption":round(float(prediction),4),
        "unit": "kw"
    }