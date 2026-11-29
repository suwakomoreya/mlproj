import pandas as pd
import numpy as np

from sklearn.ensemble import RandomForestRegressor
from sklearn.model_selection import GridSearchCV, TimeSeriesSplit
from sklearn.metrics import mean_absolute_error, mean_squared_error, r2_score

#load dataset
df = pd.read_csv("data/features.csv",index_col=0,parse_dates=True)

df = df.sort_index()
x = df.drop(columns=["next_hour_power"])
y = df["next_hour_power"]

# 70% training 15% validation 15 final testing?
n = len(df)
train_end = int(n * 0.70)
val_end = int(n * 0.85)

X_train = x.iloc[:train_end]
X_val = x.iloc[train_end:val_end]

y_train = y.iloc[:train_end]
y_val = y.iloc[train_end:val_end]

# model defined
model = RandomForestRegressor(random_state = 42, n_jobs=-1)
#hyperparameter combinations
param_grid = {"n_estimators": [100,200,300], "max_depth": [None,20,40],"min_samples_leaf": [1,2,5,7,9]}

#chronological cross validation
time_split = TimeSeriesSplit(n_splits=5)

# grid searhc
search = GridSearchCV(estimator=model, param_grid=param_grid, cv = time_split, scoring = "neg_mean_absolute_error",n_jobs=-1,verbose=1)
print(" hyperparameter searching")
search.fit(X_train,y_train)

# best configuration
print("\nbest parameters: ")
print(search.best_params_)

print("\nbest cross validation mae:")
print(-search.best_score_)

# evaluate tuned model on validation data
best_model = search.best_estimator_
predictions = best_model.predict(X_val)

#persistnece baseline
baseline_predictions = X_val["current_power"]
print("\ntuned random forest")
print("--")
print("mae:", mean_absolute_error(y_val,predictions))

print("rmse:", np.sqrt(mean_squared_error(y_val,predictions)))

print("r2:", r2_score(y_val,predictions))

print("\npersistnce baseline")
print("---")

print("mae", mean_absolute_error(y_val,baseline_predictions))
print("rmse:", np.sqrt(mean_squared_error(y_val,baseline_predictions)))
print("r2:", r2_score(y_val,baseline_predictions))