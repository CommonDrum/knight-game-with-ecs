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
