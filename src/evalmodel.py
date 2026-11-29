import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from sklearn.ensemble import RandomForestRegressor
from sklearn.metrics import mean_absolute_error,mean_squared_error,r2_score
#dataset loooaad
df = pd.read_csv("data/features.csv",index_col=0,parse_dates=True)
df= df.sort_index()
x = df.drop(columns=["next_hour_power"])
y= df["next_hour_power"]

#split chron
split = int(len(df)*0.8)
X_train = x.iloc[:split]
X_test = x.iloc[split:]
y_train =y.iloc[:split]
y_test = y.iloc[split:]

#train random forest
model = RandomForestRegressor(n_estimators=200,min_samples_leaf=2,random_state=42,n_jobs=-1)

model.fit(X_train,y_train)

# gen predict
predictions = model.predict(X_test)

#analyze errors by consumption level
results = pd.DataFrame({"actual": y_test,"predicted": predictions})
results["absolute_error"]= (results["actual"]-results["predicted"]).abs()
results["residual"] = (results["actual"]-results["predicted"])
#divide observ into consumption ranges
results["consumption_range"] = pd.cut(results["actual"],bins=[0,0.5,1,2,3,4,float("inf")],labels=["0-0.5 kW","0.5-1 kW","1-2 kW","2-3 kw","3-4 kW","4+ kW"],include_lowest=True)
#calc performance withhin eadch range
analysis = results.groupby("consumption_range",observed=False).agg(observations=("actual","count"),MAE=("absolute_error","mean"),average_residual=("residual","mean"))
print("\nerror analysis by consumption level")
print(analysis)
residuals = y_test-predictions
#graph1 actual vs predicted
plt.figure(figsize=(8,6))
plt.scatter(y_test,predictions,alpha=0.2,s=5)

# perfect prediction refernce line
plt.plot([0,7],[0,7],color="red")   
plt.xlabel("actual consumption kw")
plt.ylabel("predicted consumption kw")
plt.title("actual vs predicted consumption kw")
plt.grid()
plt.tight_layout()
plt.savefig("data/actual_vs_predicted_km.png",dpi=300)
plt.close()

#graph 2 residual distrubution
plt.figure(figsize=(8,5))
plt.hist(residuals,bins=50,edgecolor="black")
plt.xlabel("prediction error kw")
plt.ylabel("frequency")
plt.title("distribution of prediction errors")
plt.tight_layout()
plt.savefig("data/residual_distribution.png",dpi=300)
plt.close()
#graph 3 actual vs predicted over time
plt.figure(figsize=(12,5))
plt.plot(y_test.index[:300],y_test.iloc[:300],label="actual")
plt.plot(y_test.index[:300],predictions[:300],label="predicted")
plt.xlabel("date")
plt.ylabel("consumption kw")
plt.title("electricity forecast actual vsp redicted")

plt.legend()
plt.grid()
plt.tight_layout()
plt.savefig("data/forecast_over_time.png",dpi=300)
plt.close()
#evaluation
print("mae:", mean_absolute_error(y_test,predictions))
print("rmse:", np.sqrt(mean_squared_error(y_test,predictions)))
print("r2:",r2_score(y_test,predictions))