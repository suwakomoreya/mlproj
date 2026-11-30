#include <raylib.h>

#include "apiclient.hpp"

#include <bits/stdc++.h>

void drawmenu();


int screenw = GetScreenWidth();
int screenh = GetScreenHeight();

// simple frontend, just that menu and pull predicted data so far. nuthin more.
int main(){
    InitWindow(600,600,"electriciyt prediction");
    SetExitKey(KEY_TAB);
    SetTargetFPS(30);

    Rectangle button = {100,200,100,100};
    double predictedc=0.0;
    std::string error;
    bool errored = false;
    while(!WindowShouldClose()){
        Vector2 mouse = GetMousePosition();
        bool hovered= CheckCollisionPointRec(mouse,button);
        if(hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            predictionresult result = getPrediction();

            if(result.success){
                predictedc = result.consumption;
                errored = false;
            }
            else{
                error = result.error;
            }
        }
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Electricity Prediction Application", 100,20,25,WHITE);
        DrawRectangleRec(button,hovered ? DARKGRAY : GRAY);
        if(errored == false){
            DrawText(std::to_string(predictedc).c_str(),100,50,25,WHITE);
        }
        else if(errored==true){
            DrawText(error.c_str(),100,20,25,WHITE);
        }
        
        EndDrawing();
    }
    CloseWindow(); 
    return 0;
}
