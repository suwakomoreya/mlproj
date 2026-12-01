# electricity consumption prediction
regression based electricity consumption application using supervised learning
## stack
numpy for calculating
pandas data processing
matplotlib visualization
scikit ml
joblib - model loading
nlohman json data parsing

## predicting
average kw consumption of a household in the next hour using ucis data
# tutorial

here's what to put in each box. the power numbers are in kW, and the prediction is for the average power in the next hour.

## what the boxes mean

| box | what it means | format |
| --- | --- | --- |
| current power | average power in the current hour | non-negative number, like `0.65`. decimals are fine; whole numbers work too. |
| previous hour | average power in the hour before that | non-negative number; decimals are fine. |
| same hour yesterday | average power at the same time yesterday | non-negative number; decimals are fine. |
| rolling 24 hour mean | average of the 24 hours before the current hour. leave the current hour out. | non-negative number; decimals are fine. |
| prediction hour | hour you're predicting, in 24-hour time | whole number from `0` to `23`. 4 PM is `16`; midnight is `0`. |
| weekday | day of the week for the hour you're predicting | whole number: monday `0`, tuesday `1`, wednesday `2`, thursday `3`, friday `4`, saturday `5`, sunday `6`. |
| month | month for the hour you're predicting | whole number from `1` to `12`. january is `1`; december is `12`. |

the calendar boxes are for the hour being predicted. for example, if the current reading is monday at 3 PM, the prediction hour is `16` and the weekday is `0`. if the next hour crosses midnight or into a new month, use the new day or month.

## using the app

1. from the project folder, start the API with `python -m uvicorn backend.api:app --reload`.
2. open `app\electricity_app.exe`.
3. click **Edit inputs**, then click a box and type a value.
4. use a period for decimals (`1.25`). don't add `kW`, commas, or quotes.
5. click **Predict**.

the power boxes allow decimals. the calendar boxes only take whole numbers. use **Ctrl+A** to clear a box, or **Backspace** to remove the last character. if something is missing or out of range, the app will show an error.

## api example

the `/predict` endpoint expects these exact field names. enter numbers without quotes:

```json
{
  "current_power": 0.65,
  "previous_hour_power": 0.62,
  "same_hour_yesterday": 0.65,
  "rolling_mean_24h": 0.70,
  "hour": 16,
  "day_of_week": 0,
  "month": 7
}
```

the response includes `predicted_consumption`, in kW.
how to build and run
In VS Code, open the project folder and run Terminal → Run Build Task to compile the Raylib app. It will create app/electricity_app.exe.

Start the API from the project folder:
python -m uvicorn backend.api:app --reload
Then, in another terminal or from File Explorer, run:
.\app\electricity_app.exe