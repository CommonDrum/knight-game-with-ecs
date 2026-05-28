#include "core/state.h"
#include "core/utils.h"
#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#pragma GCC diagnostic pop
#include "core/game.h"
#include "core/ecs.h"
#include "core/masks.h"
#include "components/components.h"
#include "systems/registry.h"
#include "systems/systems.h"
#include "prefabs/prefabs.h"
#include "core/assets.h"

#define STARTING_KNIGHTS 3
#define STARTING_ARCHERS 2
#define REWARD_PICKS     5

static const char* difficulty_name(Difficulty d)
{
    switch (d) {
        case DIFF_EASY: return "EASY";
        case DIFF_MID:  return "MID";
        case DIFF_HARD: return "HARD";
        default:        return "?";
    }
}

void main_menu(void)
{
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawTexturePro(
        mainMenuBg,
        (Rectangle){ 0, 0, mainMenuBg.width, mainMenuBg.height },
        (Rectangle){ 0, 0, sw, sh },
        (Vector2){ 0, 0 }, 0.0f, WHITE);

    float bw = sw * 0.25f;
    float bh = sh * 0.08f;
    float gap = bh * 0.4f;
    float x = (sw - bw) / 2.0f;
    float y = (sh - (3 * bh + 2 * gap)) / 2.0f;

    GuiSetStyle(DEFAULT, TEXT_SIZE, (int)(bh * 0.4f));

    if (GuiButton((Rectangle){ x, y + 0 * (bh + gap), bw, bh }, "New Game")) {
        current_difficulty = DIFF_EASY;
        battles_completed_in_difficulty = 0;
        crew_knights = STARTING_KNIGHTS;
        crew_archers = STARTING_ARCHERS;
        shuffle_map_pool();
        reward_picks_remaining = REWARD_PICKS;
        screen = SCREEN_PREBATTLE;
    }
    if (GuiButton((Rectangle){ x, y + 1 * (bh + gap), bw, bh }, "Settings")) {
    }
    GuiButton((Rectangle){ x, y + 2 * (bh + gap), bw, bh }, "Credits");
}

void prebattle_screen(void)
{
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawRectangle(0, 0, sw, sh, (Color){20, 20, 30, 255});

    float bw = sw * 0.25f;
    float bh = sh * 0.08f;
    float gap = bh * 0.4f;
    float x = (sw - bw) / 2.0f;
    float y = sh * 0.15f;

    GuiSetStyle(DEFAULT, TEXT_SIZE, (int)(bh * 0.4f));
    GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0xEEEEEEFF);

    char header[128];
    snprintf(header, sizeof(header), "%s   -   Battle %d / %d",
             difficulty_name(current_difficulty),
             battles_completed_in_difficulty + 1,
             BATTLES_PER_DIFFICULTY);
    GuiLabel((Rectangle){ x, y, bw, bh }, header);

    char crew_line[128];
    snprintf(crew_line, sizeof(crew_line), "Crew  -  Knights: %d   Archers: %d",
             crew_knights, crew_archers);
    GuiLabel((Rectangle){ x, y + 1 * (bh + gap), bw, bh }, crew_line);

    char picks_line[64];
    snprintf(picks_line, sizeof(picks_line), "Reward picks left: %d",
             reward_picks_remaining);
    GuiLabel((Rectangle){ x, y + 2 * (bh + gap), bw, bh }, picks_line);

    bool picks_disabled = (reward_picks_remaining <= 0);
    if (picks_disabled) GuiSetState(STATE_DISABLED);
    if (GuiButton((Rectangle){ x, y + 3 * (bh + gap), bw, bh }, "+1 Knight")) {
        crew_knights++;
        reward_picks_remaining--;
    }
    if (GuiButton((Rectangle){ x, y + 4 * (bh + gap), bw, bh }, "+1 Archer")) {
        crew_archers++;
        reward_picks_remaining--;
    }
    if (picks_disabled) GuiSetState(STATE_NORMAL);

    bool start_disabled = (reward_picks_remaining > 0);
    if (start_disabled) GuiSetState(STATE_DISABLED);
    if (GuiButton((Rectangle){ x, y + 5 * (bh + gap), bw, bh }, "Start Battle")) {
        start_battle();
        screen = SCREEN_BATTLE;
    }
    if (start_disabled) GuiSetState(STATE_NORMAL);
}

void battle_screen(void)
{
    DrawTexturePro(
        battlefieldBg,
        (Rectangle){ 0, 0, battlefieldBg.width, battlefieldBg.height },
        (Rectangle){ 0, 0, GetScreenWidth(), GetScreenHeight() },
        (Vector2){ 0, 0 }, 0.0f, WHITE);

    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    GuiSetStyle(DEFAULT, TEXT_SIZE, (int)(sh * 0.025f));
    GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0xFFFFFFFF);
    char hud[128];
    snprintf(hud, sizeof(hud), "%s  Battle %d/%d   Crew K:%d A:%d",
             difficulty_name(current_difficulty),
             battles_completed_in_difficulty + 1,
             BATTLES_PER_DIFFICULTY,
             crew_knights, crew_archers);
    GuiLabel((Rectangle){ sw * 0.02f, sh * 0.02f, sw * 0.5f, sh * 0.04f }, hud);

    if (!combat_running) {
        float bw = sw * 0.18f;
        float bh = sh * 0.07f;
        float x = (sw - bw) / 2.0f;
        float y = sh - bh - sh * 0.04f;
        GuiSetStyle(DEFAULT, TEXT_SIZE, (int)(bh * 0.4f));
        if (GuiButton((Rectangle){ x, y, bw, bh }, "FIGHT!")) {
            combat_running = true;
        }
        return;
    }

    if (battle_active && ally_count == 0) {
        reset_entities();
        battle_active = false;
        combat_running = false;
        screen = SCREEN_DEFEAT;
        return;
    }

    if (battle_active && enemy_count == 0) {
        collect_survivors_into_crew();
        reset_entities();
        battle_active = false;
        combat_running = false;
        battles_completed_in_difficulty++;

        if (battles_completed_in_difficulty >= BATTLES_PER_DIFFICULTY) {
            battles_completed_in_difficulty = 0;
            current_difficulty++;
            if (current_difficulty == DIFF_DONE) {
                screen = SCREEN_VICTORY;
                return;
            }
            shuffle_map_pool();
        }
        reward_picks_remaining = REWARD_PICKS;
        screen = SCREEN_PREBATTLE;
    }
}

void defeat_screen(void)
{
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawRectangle(0, 0, sw, sh, (Color){20, 5, 5, 255});

    float bw = sw * 0.25f;
    float bh = sh * 0.08f;
    float gap = bh * 0.4f;
    float x = (sw - bw) / 2.0f;
    float y = sh * 0.35f;

    GuiSetStyle(DEFAULT, TEXT_SIZE, (int)(bh * 0.5f));
    GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0xCC2222FF);
    GuiLabel((Rectangle){ x, y, bw, bh }, "DEFEAT");

    GuiSetStyle(DEFAULT, TEXT_SIZE, (int)(bh * 0.4f));
    GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0xEEEEEEFF);
    if (GuiButton((Rectangle){ x, y + 2 * (bh + gap), bw, bh }, "Main Menu")) {
        reset_entities();
        crew_knights = 0;
        crew_archers = 0;
        current_difficulty = DIFF_EASY;
        battles_completed_in_difficulty = 0;
        screen = SCREEN_MAIN_MENU;
    }
}

void victory_screen(void)
{
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawRectangle(0, 0, sw, sh, (Color){10, 10, 20, 255});

    float bw = sw * 0.25f;
    float bh = sh * 0.08f;
    float gap = bh * 0.4f;
    float x = (sw - bw) / 2.0f;
    float y = sh * 0.35f;

    GuiSetStyle(DEFAULT, TEXT_SIZE, (int)(bh * 0.5f));
    GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0xFFD700FF);
    GuiLabel((Rectangle){ x, y, bw, bh }, "VICTORY!");

    GuiSetStyle(DEFAULT, TEXT_SIZE, (int)(bh * 0.4f));
    GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0xEEEEEEFF);
    if (GuiButton((Rectangle){ x, y + 2 * (bh + gap), bw, bh }, "Main Menu")) {
        reset_entities();
        crew_knights = 0;
        crew_archers = 0;
        current_difficulty = DIFF_EASY;
        battles_completed_in_difficulty = 0;
        screen = SCREEN_MAIN_MENU;
    }
}

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    srand((unsigned)time(NULL));

    systems_init();

    camera = (Camera2D){0};
    camera.target = (Vector2){600, 300};
    camera_base_offset = (Vector2){screenWidth / 2.0f, screenHeight / 2.0f};
    camera.offset = camera_base_offset;
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    load_assets();

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        if (IsWindowResized())
        {
            camera_base_offset = (Vector2){GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};
            screenHeight = GetScreenHeight();
            screenWidth = GetScreenWidth();
            camera.zoom = GetScreenHeight() / 1080.0f;
        }
        run_global_systems();
        if (screen == SCREEN_BATTLE && combat_running) {
            run_update_systems();
        }

        BeginDrawing();
        ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));

        switch (screen) {
            case SCREEN_MAIN_MENU: main_menu();        break;
            case SCREEN_PREBATTLE: prebattle_screen(); break;
            case SCREEN_BATTLE:    battle_screen();    break;
            case SCREEN_VICTORY:   victory_screen();   break;
            case SCREEN_DEFEAT:    defeat_screen();    break;
        }

        if (screen == SCREEN_BATTLE) {
            BeginMode2D(camera);
            run_draw_systems();
            EndMode2D();
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
