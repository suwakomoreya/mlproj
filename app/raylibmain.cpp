#include <raylib.h>

#include "apiclient.hpp"

#include <array>
#include <cmath>
#include <string>

namespace {

enum class Screen { menu, inputs };

struct InputField {
    const char* label;
    Rectangle bounds;
    std::string value;
    bool decimal;
    bool active = false;
};

bool parseDouble(const InputField& field, double& value) {
    try {
        std::size_t used = 0;
        value = std::stod(field.value, &used);
        return used == field.value.size() && std::isfinite(value) && value >= 0.0;
    } catch (...) {
        return false;
    }
}

bool parseInt(const InputField& field, int& value) {
    try {
        std::size_t used = 0;
        value = std::stoi(field.value, &used);
        return used == field.value.size();
    } catch (...) {
        return false;
    }
}

bool readInputs(const std::array<InputField, 7>& fields, predictioninput& input,
                std::string& error) {
    if (!parseDouble(fields[0], input.current_power) ||
        !parseDouble(fields[1], input.previous_hour_power) ||
        !parseDouble(fields[2], input.same_hour_yesterday) ||
        !parseDouble(fields[3], input.rolling_mean_24h)) {
        error = "Power values must be non-negative numbers.";
        return false;
    }
    if (!parseInt(fields[4], input.hour) || input.hour < 0 || input.hour > 23) {
        error = "Hour must be a whole number from 0 to 23.";
        return false;
    }
    if (!parseInt(fields[5], input.day_of_week) || input.day_of_week < 0 || input.day_of_week > 6) {
        error = "Day of week must be a whole number from 0 to 6 (Monday to Sunday).";
        return false;
    }
    if (!parseInt(fields[6], input.month) || input.month < 1 || input.month > 12) {
        error = "Month must be a whole number from 1 to 12.";
        return false;
    }
    return true;
}

void editField(InputField& field) {
    if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_A)) {
        field.value.clear();
    }

    int key = GetCharPressed();
    while (key > 0) {
        const bool digit = key >= '0' && key <= '9';
        const bool decimalPoint = field.decimal && key == '.' && field.value.find('.') == std::string::npos;
        if (digit || decimalPoint) {
            field.value.push_back(static_cast<char>(key));
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !field.value.empty()) {
        field.value.pop_back();
    }
}

void drawButton(Rectangle bounds, const char* label, bool hovered) {
    DrawRectangleRec(bounds, hovered ? DARKGRAY : GRAY);
    DrawRectangleLinesEx(bounds, 2, WHITE);
    const int textWidth = MeasureText(label, 20);
    DrawText(label, static_cast<int>(bounds.x + (bounds.width - textWidth) / 2),
             static_cast<int>(bounds.y + (bounds.height - 20) / 2), 20, WHITE);
}

} // namespace

int main() {
    InitWindow(640, 600, "Electricity Prediction");
    SetExitKey(KEY_TAB);
    SetTargetFPS(30);

    Screen currentScreen = Screen::menu;
    std::array<InputField, 7> fields{{
        {"Current power (kW)", {32, 112, 260, 42}, "", true},
        {"Previous hour (kW)", {32, 212, 260, 42}, "", true},
        {"Same hour yesterday (kW)", {32, 312, 260, 42}, "", true},
        {"Rolling 24 hour mean (kW)", {32, 412, 260, 42}, "", true},
        {"Prediction hour (0-23)", {348, 112, 260, 42}, "", false},
        {"Weekday (Mon=0, Sun=6)", {348, 212, 260, 42}, "", false},
        {"Month (1-12)", {348, 312, 260, 42}, "", false}
    }};

    const Rectangle editButton{80, 260, 220, 60};
    const Rectangle predictButton{340, 260, 220, 60};
    const Rectangle backButton{32, 520, 180, 48};
    const Rectangle formPredictButton{428, 520, 180, 48};

    bool hasPrediction = false;
    double predictedConsumption = 0.0;
    std::string statusMessage;
    bool statusIsError = false;

    while (!WindowShouldClose()) {
        const Vector2 mouse = GetMousePosition();
        const bool leftClick = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        predictioninput input{};

        if (currentScreen == Screen::menu) {
            if (leftClick && CheckCollisionPointRec(mouse, editButton)) {
                currentScreen = Screen::inputs;
                statusMessage.clear();
            } else if (leftClick && CheckCollisionPointRec(mouse, predictButton)) {
                if (readInputs(fields, input, statusMessage)) {
                    const predictionresult result = getPrediction(input);
                    if (result.success) {
                        predictedConsumption = result.consumption;
                        hasPrediction = true;
                        statusMessage = "Prediction complete.";
                        statusIsError = false;
                    } else {
                        statusMessage = result.error;
                        statusIsError = true;
                    }
                } else {
                    statusIsError = true;
                }
            }
        } else {
            if (leftClick) {
                for (auto& field : fields) {
                    field.active = CheckCollisionPointRec(mouse, field.bounds);
                }
                if (CheckCollisionPointRec(mouse, backButton)) {
                    currentScreen = Screen::menu;
                    statusMessage.clear();
                } else if (CheckCollisionPointRec(mouse, formPredictButton)) {
                    if (readInputs(fields, input, statusMessage)) {
                        const predictionresult result = getPrediction(input);
                        if (result.success) {
                            predictedConsumption = result.consumption;
                            hasPrediction = true;
                            statusMessage = "Prediction complete.";
                            statusIsError = false;
                            currentScreen = Screen::menu;
                        } else {
                            statusMessage = result.error;
                            statusIsError = true;
                        }
                    } else {
                        statusIsError = true;
                    }
                }
            }
            for (auto& field : fields) {
                if (field.active) {
                    editField(field);
                }
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        if (currentScreen == Screen::menu) {
            DrawText("Electricity Prediction", 32, 60, 32, RAYWHITE);
            if (hasPrediction) {
                const std::string result = "Next hour average power: " +
                    std::to_string(predictedConsumption) + " kW";
                DrawText(result.c_str(), 32, 150, 24, RAYWHITE);
            } else {
                DrawText("Enter your recent readings and the prediction time.", 32, 150, 20, LIGHTGRAY);
            }
            drawButton(editButton, "Edit inputs", CheckCollisionPointRec(mouse, editButton));
            drawButton(predictButton, "Predict", CheckCollisionPointRec(mouse, predictButton));
            if (!statusMessage.empty()) {
                DrawText(statusMessage.c_str(), 32, 370, 18, statusIsError ? RED : GREEN);
            }
        } else {
            DrawText("Prediction inputs", 32, 28, 30, RAYWHITE);
            for (auto& field : fields) {
                DrawText(field.label, static_cast<int>(field.bounds.x),
                         static_cast<int>(field.bounds.y - 26), 18, LIGHTGRAY);
                DrawRectangleRec(field.bounds, RAYWHITE);
                DrawRectangleLinesEx(field.bounds, 2, field.active ? SKYBLUE : GRAY);
                DrawText(field.value.c_str(), static_cast<int>(field.bounds.x + 10),
                         static_cast<int>(field.bounds.y + 10), 20, BLACK);
            }
            DrawText("Power values are average kW. Weekday uses Monday = 0.", 32, 480, 16, LIGHTGRAY);
            if (!statusMessage.empty()) {
                DrawText(statusMessage.c_str(), 32, 500, 16, statusIsError ? RED : GREEN);
            }
            drawButton(backButton, "Back", CheckCollisionPointRec(mouse, backButton));
            drawButton(formPredictButton, "Predict", CheckCollisionPointRec(mouse, formPredictButton));
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
