#pragma once

#ifndef CONSTS
#define CONSTS

enum class ScreenId {
    MAIN_MENU,
    CUTSCENE,
    GAME,
    SOUND,
    LOOT,
    INVENTORY,
    LEVEL_SELECT,
    LEVEL_COMPLETE,
    LEVEL_TRANSITION
};

enum class EnemyType
{
    BASIC,
    FAST,
    TANK,
    RANGED,
    HEALER,
    BOSS
};

enum class LevelTheme {
    FOREST,
    CAVE,
    DESERT,
    CASTLE,
    BOSS
};

enum class LevelState {
    PLAYING,
    COMPLETED,
    FAILED
};

const float scale = 1.5;

#endif
