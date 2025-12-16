#include <raylib.h>
#include <iostream>
#include <string>
#include <vector>

#include <chrono>
#include <thread>

#include "../include/utils.hpp"

using namespace std;
using namespace utils;

enum MicrowaveState {
    IDLE,
    RUNNING
};

int main() {
  const int SCREEN_WIDTH = 800;
  const int SCREEN_HEIGHT = 450;

  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Microwave 🌮");
  SetTargetFPS(60);

  MicrowaveState state = IDLE;

  int micro[4] {0,0,0,0};

  int minutes = 0;
  int seconds = 0;

  double lastTick = 0;

  // Spinning Fish
  vector<string> fishFrames = {
    "><(((('>",    // frame 1
    " >(((('>",    // frame 2
    "  >(((('>",   // frame 3
    "   ><(((",    // frame 4
    "    ><((",    // frame 5
    "     ><>",    // frame 6
    "      ><",    // frame 7
    "       ><",   // frame 8
    "       <><",  // frame 9
    "      <((",   // frame 10
    "     <(((",   // frame 11
    "    <(((('",  // frame 12
    "   <(((('",   // frame 13
    "  <(((('",    // frame 14
    " <'((((><",   // frame 15
    "><(((('>"     // frame 16
  };
  int fishFrameIndex = 0;
  double lastFishTick = 0;

  while (!WindowShouldClose()) {

    // Math 👍
    minutes = micro[3] * 10 + micro[2];
    seconds = micro[1] * 10 + micro[0];

    // get keycodes
    // if return microwave 👍
    if (IsKeyPressed(KEY_Q)) return 0;

    if (state == IDLE) {

      // Convert digits → time
      minutes = micro[3] * 10 + micro[2];
      seconds = micro[1] * 10 + micro[0];

      // Digit entry
      for (int key = KEY_ZERO; key <= KEY_NINE; key++) {
        if (IsKeyPressed(key) && micro[3] == 0) {
          for (int i = 3; i > 0; i--) {
            micro[i] = micro[i - 1];
          }
          micro[0] = key - KEY_ZERO;
        }
      }

      if (IsKeyPressed(KEY_BACKSPACE)) {
        for (int i = 0; i < 3; i++) {
          micro[i] = micro[i + 1];
        }
      }

      // Start
      if (IsKeyPressed(KEY_ENTER) && (minutes > 0 || seconds > 0)) {
        state = RUNNING;
        lastTick = GetTime();
      }
    }

    if (state == RUNNING) {

      if (GetTime() - lastTick >= 1.0) {
        lastTick = GetTime();

        if (seconds > 0) {
          seconds--;
        } else if (minutes > 0) {
          minutes--;
          seconds = 59;
        } else {
          state = IDLE; // finished
        }

        // Sync time → digits (ONE DIRECTION)
        micro[3] = minutes / 10;
        micro[2] = minutes % 10;
        micro[1] = seconds / 10;
        micro[0] = seconds % 10;
      }
    }

    if (GetTime() - lastFishTick >= 0.1) { // 100ms per frame
      lastFishTick = GetTime();
      fishFrameIndex = (fishFrameIndex + 1) % fishFrames.size();
    }


    BeginDrawing();
      ClearBackground(BLACK);
    
      DrawText(TextFormat("%02d:%02d", minutes, seconds), SCREEN_WIDTH / 2 - 180, SCREEN_HEIGHT / 2 - 50, 100, LIGHTGRAY);
      DrawText(state == RUNNING ? "RUNNING" : "IDLE", 20, 20, 30, state == RUNNING ? RED : DARKGRAY);
      DrawText(fishFrames[fishFrameIndex].c_str(), 3 * SCREEN_WIDTH / 4 - 60, 20, 30, BLUE);
    EndDrawing();
  }


  CloseWindow();

  return 0;
}

