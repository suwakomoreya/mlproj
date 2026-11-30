#include <raylib.h>

#include "apiclient.hpp"

#include <bits/stdc++.h>

void drawmenu();


int screenw = GetScreenWidth();
int screenh = GetScreenHeight();

/*
feature importance:
current_power          0.711322
hour                   0.122226
rolling_mean_24h       0.049258
previous_hour_power    0.042638
same_hour_yesterday    0.031427
day_of_week            0.023453
month                  0.019676
dtype: float64
(taken from final_eval.py in src)
*/
// simple frontend, just that menu and pull predicted data so far. nuthin more.
enum class screen{
    menu,
    features
};
struct textbox{
    Rectangle bounds;
    std::string text;
    bool active = false;
};
int main(){
    InitWindow(600,600,"electriciyt prediction");
    SetExitKey(KEY_TAB);
    SetTargetFPS(30);
    screen currentscreen = screen::menu;
    predictioninput input{};
    input.current_power = 0.65;
    input.previous_hour_power= 0.62;
    input.same_hour_yesterday = 0.65;
    input.rolling_mean_24h = 0.70;

    input.hour =1;
    input.day_of_week =1;
    input.month =11;
    
    Rectangle button = {100,200,100,100};
    textbox currentpower = {
        {100,100,100,50},
        "CurrentPower",
        false
    };
    textbox previoushourpower = {
        {100,200,100,50},
        "PreviousHourPower",
        false
    };
    textbox samehouryesterday = {
        {100,300,100,50},
        "SameHourYesterday",
        false
    };
    textbox rollingmean24h = {
        {100,400,100,50},
        "RollingMean24H",
        false
    };
    textbox hour={
        {400,100,100,50},
        "Hour",
        false
    };
    textbox dayofweek={
        {400,200,100,50},
        "DayOfWeek",
        false
    };
    textbox month={
        {400,300,100,50},
        "Month",
        false
    };

    double predictedc=0.0;
    std::string error;
    bool errored = false;
    while(!WindowShouldClose()){
        Vector2 mouse = GetMousePosition();
        bool hovered = CheckCollisionPointRec(mouse,button);

        if(IsKeyPressed(KEY_Q)){
            if(currentscreen == screen::menu){
                currentscreen = screen::features;
            }
            else if(currentscreen == screen::features){
                currentscreen = screen::menu;
            }
        }


        if(currentscreen == screen::menu){
            if(hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                predictionresult result = getPrediction(input);
                if(result.success){
                    predictedc = result.consumption;
                    errored=false;
                }
                else{
                    error = result.error;
                }
            }

        }
        if(currentscreen == screen::features){
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                currentpower.active = CheckCollisionPointRec(mouse,currentpower.bounds);
                previoushourpower.active = CheckCollisionPointRec(mouse,previoushourpower.bounds);
                samehouryesterday.active = CheckCollisionPointRec(mouse,samehouryesterday.bounds);
                rollingmean24h.active = CheckCollisionPointRec(mouse,rollingmean24h.bounds);
                hour.active = CheckCollisionPointRec(mouse,hour.bounds);
                dayofweek.active = CheckCollisionPointRec(mouse,dayofweek.bounds);
                month.active = CheckCollisionPointRec(mouse, month.bounds);
            }
            if(currentpower.active){
                int key = GetCharPressed();
                while(key>0){
                    if(key>=32 && key <= 126){
                        currentpower.text += static_cast<char>(key);
                    }
                    key = GetCharPressed();
                }
                if(IsKeyPressed(KEY_BACKSPACE)&& !currentpower.text.empty()){
                    currentpower.text.pop_back();
                }
            }
            if(previoushourpower.active){
                int key = GetCharPressed();
                while(key>0){
                    if(key>=32&& key<= 126){
                        previoushourpower.text += static_cast<char>(key);

                    }
                    key = GetCharPressed();
                }
                if(IsKeyPressed(KEY_BACKSPACE)&& !previoushourpower.text.empty()){
                    previoushourpower.text.pop_back();
                }
            }
            if(samehouryesterday.active){
                int key = GetCharPressed();
                while(key>0){
                    if(key>=32 && key<= 126){
                        samehouryesterday.text += static_cast<char>(key);
                    }
                    key = GetCharPressed();
                }
                if(IsKeyPressed(KEY_BACKSPACE)&& !samehouryesterday.text.empty()){
                    samehouryesterday.text.pop_back();
                }
            }
            if(rollingmean24h.active){
                int key = GetCharPressed();
                while(key>0){
                    if(key>=32 && key<= 126){
                        rollingmean24h.text += static_cast<char>(key);

                    }
                    if(IsKeyPressed(KEY_BACKSPACE)&& !rollingmean24h.text.empty()){
                        rollingmean24h.text.pop_back();
                    }
                }
            }

            // int based

            if(hour.active){
                int key = GetCharPressed();
                while(key>0){
                    if(key>=32 && key<=126){
                        hour.text += static_cast<char>(key);

                    }
                    if(IsKeyPressed(KEY_BACKSPACE)&& !hour.text.empty()){
                        hour.text.pop_back();
                    }
                }
            }
            if(dayofweek.active){
                int key = GetCharPressed();
                while(key>0){
                    if(key>=32 && key<=126){
                        dayofweek.text += static_cast<char>(key);
                    }
                    if(IsKeyPressed(KEY_BACKSPACE)&& !dayofweek.text.empty()){
                        dayofweek.text.pop_back();
                    }
                }
            }
            if(month.active){
                int key = GetCharPressed();
                while(key>0){
                    if(key>=32 && key<= 126){
                        month.text += static_cast<char>(key);
                    }
                    if(IsKeyPressed(KEY_BACKSPACE)&& !month.text.empty()){
                        month.text.pop_back();
                    }
                }
            }
            
        }
    
        
        BeginDrawing();
        ClearBackground(BLACK);

        if(currentscreen == screen::menu){
            DrawText("Electricity Prediction Application", 100,20,25,WHITE);
            DrawRectangleRec(button,hovered ? DARKGRAY : GRAY);
            if(errored == false){
                DrawText(std::to_string(predictedc).c_str(),100,50,25,WHITE);
            }
            else if(errored == true){
                DrawText(error.c_str(),100,20,25,WHITE);
            }
        } //menu
        if(currentscreen == screen::features){
            DrawText("Input",100,20,25,WHITE);

            //CURRENTPOWER
            DrawRectangleRec(currentpower.bounds,WHITE);
            DrawRectangleLinesEx(currentpower.bounds,2,currentpower.active ? BLUE : GRAY);
            DrawText(currentpower.text.c_str(),currentpower.bounds.x+10,currentpower.bounds.y+15,20,BLACK);

            //PREVIOUSHOURPOWER
            DrawRectangleRec(previoushourpower.bounds,WHITE);
            DrawRectangleLinesEx(previoushourpower.bounds,2,previoushourpower.active ? BLUE : GRAY);
            DrawText(previoushourpower.text.c_str(),previoushourpower.bounds.x+10,previoushourpower.bounds.y+15,20,BLACK);

            //SAMEHOURYESTERDAY
            DrawRectangleRec(samehouryesterday.bounds,WHITE);
            DrawRectangleLinesEx(samehouryesterday.bounds, 2, samehouryesterday.active ? BLUE : GRAY);
            DrawText(samehouryesterday.text.c_str(),samehouryesterday.bounds.x+10,samehouryesterday.bounds.y+15,20,BLACK);
            //ROLLINGMEAN24H
            DrawRectangleRec(rollingmean24h.bounds,WHITE);
            DrawRectangleLinesEx(rollingmean24h.bounds,2,rollingmean24h.active? BLUE:GRAY);
            DrawText(rollingmean24h.text.c_str(),rollingmean24h.bounds.x+10,rollingmean24h.bounds.y+15,20,BLACK);
            //HOUR
            DrawRectangleRec(hour.bounds,WHITE);
            DrawRectangleLinesEx(hour.bounds,2,hour.active? BLUE:GRAY);
            DrawText(hour.text.c_str(),hour.bounds.x+10,hour.bounds.y+15,20,BLACK);
            // DAYOFWEEK
            DrawRectangleRec(dayofweek.bounds,WHITE);
            DrawRectangleLinesEx(dayofweek.bounds,2,dayofweek.active? BLUE:GRAY);
            DrawText(dayofweek.text.c_str(),dayofweek.bounds.x+10,dayofweek.bounds.y+15,20,BLACK);
            // MONTH
            DrawRectangleRec(month.bounds,WHITE);
            DrawRectangleLinesEx(month.bounds,2,month.active?BLUE:GRAY);
            DrawText(month.text.c_str(),month.bounds.x+10,month.bounds.y+15,20,BLACK);

        }
        EndDrawing();
    }
    CloseWindow(); 
    return 0;
}
