#ifndef TYPES_H
#define TYPES_H

struct Vec2 {
    float x = 0.f;
    float y = 0.f;
};

struct Rect {
    float x = 0.f;
    float y = 0.f;
    float w = 0.f;
    float h = 0.f;
};

enum class InputAction {
    None,
    MenuUp,
    MenuDown,
    Confirm,
    Back,
    ResetScores,
    Snapshot,
    SaveGame,
    Pause
};

#endif