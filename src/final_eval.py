import pandas as pd
import numpy as np
import joblib

from sklearn.ensemble import RandomForestRegressor
from sklearn.metrics import (mean_absolute_error,mean_squared_error,r2_score)

#load dataset
df = pd.read_csv("data/features.csv",index_col=0,parse_dates=True)
df = df.sort_index()

X= df.drop(columns="next_hour_power")
y = df["next_hour_power"]

#split dataset
n = len(df)
train_end = int(n*0.70)
val_end = int(n* 0.85)

# use training and validation for training
X_train_final = X.iloc[:val_end]
y_train_final = y.iloc[:val_end]

# untouched final test set
X_test = X.iloc[val_end:]
y_test = y.iloc[val_end:]
print("final observations:", len(X_train_final))
print("final test observations:", len(X_test))

#intialized selected model
final_model = RandomForestRegressor(
    n_estimators=300,
    max_depth=20,
    min_samples_leaf=9,
    random_state=42,
    n_jobs=-1 # wow i shouldvve just formatted like this from the start. also this is froim my hperparamter tuning
)
#train
print("\ntraining final model")
final_model.fit(X_train_final,y_train_final)
#predict
predictions = final_model.predict(X_test)
#persistnec baseline
baseline_predictions = X_test["current_power"]
#eval funct
def evaluate(name,actual,predicted):
    print(f"\n{name}")          
    print("----")
    print("mae:",mean_absolute_error(actual,predicted))
    print("rmse:",np.sqrt(mean_squared_error(actual,predicted)))
    print("r2:", r2_score(actual,predicted))

#compare
evaluate("final random forest",y_test,predictions)
evaluate("persistence baseline", y_test,baseline_predictions)
#feature importance
importance = pd.Series(
    final_model.feature_importances_,
    index=X.columns
).sort_values(ascending=False)

print("\nfeature importance:")
print(importance)

#save the model (and metadata)
artifact ={
    "model": final_model,
    "features": list(X.columns)
}
joblib.dump(artifact,"models/electricity_model.joblib")
print("\nmodel saved")