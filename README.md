# Electricity consumption prediction

A Qt desktop application for predicting a household's average power use during the next hour. The prediction model is served by the Python API.

## Stack

- Qt 6 Widgets and Network for the Windows desktop application
- FastAPI, pandas, scikit-learn, and joblib for the prediction API

## Run the application

1. From the project folder, start the API: `python -m uvicorn backend.api:app --reload`.
2. In VS Code, run **Terminal → Run Build Task** to build the Qt app. The executable is created at `build/electricity_app.exe`.
3. Run `build\electricity_app.exe`.

The build task uses the Qt 6.12.0 MinGW installation at `C:\Qt\6.12.0\mingw_64`, CMake, Ninja, and the Qt MinGW 13.1 compiler configured in `.vscode/tasks.json`.

## Input guide

The power numbers are in kW, and the prediction is for average power in the next hour.

| Input | Meaning | Format |
| --- | --- | --- |
| Current power | Average power in the current hour | Non-negative number, such as `0.65` |
| Previous hour | Average power in the hour before that | Non-negative number |
| Same hour yesterday | Average power at the same time yesterday | Non-negative number |
| Rolling 24 hour mean | Average of the 24 hours before the current hour; leave the current hour out | Non-negative number |
| Prediction hour | Hour being predicted, in 24-hour time | Whole number from `0` to `23` |
| Weekday | Day of the week for the hour being predicted | Monday `0` through Sunday `6` |
| Month | Month for the hour being predicted | Whole number from `1` to `12` |

The calendar inputs describe the hour being predicted. For example, if the current reading is Monday at 3 PM, the prediction hour is `16` and the weekday is `0`. If the next hour crosses midnight or into a new month, use the new day or month.

Power inputs accept non-negative decimal values. Calendar inputs accept whole numbers in the listed ranges. Choose **Edit inputs**, fill in all seven values, then choose **Predict**. The app checks the values and shows an error if the API is unavailable or returns an invalid response.

## API example

The `/predict` endpoint expects these field names:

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

The response includes `predicted_consumption`, in kW.
