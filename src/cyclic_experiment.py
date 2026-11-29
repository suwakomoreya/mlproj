import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

from sklearn.ensemble import RandomForestRegressor
from sklearn.metrics import mean_absolute_error, mean_squared_error, r2_score

df = pd.read_csv("data/features.csv",index_col=0,parse_dates=True)
df = df.sort_index()

#original features
X_original = df.drop(columns={"next_hour_power"})
#create cyclical features
X_cyclic = X_original.copy()

X_cyclic["hour_sin"] = np.sin(2 * np.pi * X_cyclic["hour"]/24)
X_cyclic["hour_cos"] = np.cos(2 * np.pi * X_cyclic["hour"]/24)

X_cyclic["day_sin"] = np.sin(2 * np.pi * X_cyclic["day_of_week"]/7)
X_cyclic["day_cos"] = np.cos(2 * np.pi * X_cyclic["day_of_week"]/7)

X_cyclic["month_sin"] = np.sin(2 * np.pi * (X_cyclic["month"] - 1)/12) 
X_cyclic["month_cos"] = np.cos(2 * np.pi * (X_cyclic["month"] - 1)/12)

# remove original numerical time features
X_cyclic = X_cyclic.drop(columns=["hour","day_of_week","month"])
y= df["next_hour_power"]
#chronological train/validation/test  split
n = len(df)

train_end = int(n * 0.70)
val_end = int(n * 0.85)

X_train_original = X_original.iloc[:train_end]
X_val_original = X_original.iloc[train_end:val_end]

X_train_cyclic = X_cyclic.iloc[:train_end]
X_val_cyclic = X_cyclic.iloc[train_end:val_end]

y_train = y.iloc[:train_end]
y_val = y.iloc[train_end:val_end]

#train original model
original_model = RandomForestRegressor(n_estimators=200,min_samples_leaf=2,random_state=42,n_jobs=-1)
original_model.fit(X_train_original, y_train)
#train cyclical model
cyclic_model = RandomForestRegressor(n_estimators=200,min_samples_leaf=2,random_state=42,n_jobs=-1)
cyclic_model.fit(X_train_cyclic,y_train)
# generate validation predictions
original_predictions = original_model.predict(X_val_original)

cyclic_predictions = cyclic_model.predict(X_val_cyclic)

# eval functr
def evaluate(name,actual, predictions):
    print(f"\n{name}")
    print("----")
    print("MAE:", mean_absolute_error(actual,predictions))
    print("RMSE:", np.sqrt(mean_squared_error(actual,predictions)))
    print("R2:", r2_score(actual,predictions))
#compare
evaluate("original random forest",y_val,original_predictions)
evaluate("cyclical random forest",y_val,cyclic_predictions)

baseline_predictions = X_val_original["current_power"]
evaluate("persistence baseline",y_val,baseline_predictions)