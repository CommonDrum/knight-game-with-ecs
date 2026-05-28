#pragma once

typedef enum {
    MENU,
    OVERWORLD,
    BATTLE,
} MainState;

typedef enum {
    PAUSE_MENU,
    PAUSE,
    PLAY,
} PauseState;

typedef struct {
    MainState main;
    PauseState pause;
} StateManager;

typedef enum {
    DIFF_EASY,
    DIFF_MID,
    DIFF_HARD,
    DIFF_DONE,
} Difficulty;

typedef enum {
    SCREEN_MAIN_MENU,
    SCREEN_PREBATTLE,
    SCREEN_BATTLE,
    SCREEN_VICTORY,
    SCREEN_DEFEAT,
} Screen;
