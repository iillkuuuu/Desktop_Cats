#pragma once
#include "../core/GhostOverlay.h"
#include "SkinRoyal.h"
#include "SkinCyber.h"
#include "SkinNinja.h"
#include "SkinRealistic.h"
#include "SkinAstro.h"
#include "SkinWizard.h"
#include "SkinPirate.h"
#include "SkinWinter.h"
#include "SkinParty.h"
#include <vector>
#include <string>
#include <random>
#include <algorithm>

struct ColorRGB
{
    uint8_t r, g, b;
};

struct CatPalette
{
    std::string name;
    ColorRGB body, accent, eyes;
};

struct CatSkinSet
{
    std::string skinName;
    const Sprite *Idle;
    const Sprite *Walk;
    const Sprite *Blink;
    const Sprite *Jump;
    const Sprite *Fall;
    const Sprite *Climb1;
    const Sprite *Climb2;
    const Sprite *Grabbed;
    const Sprite *Sleep;
};

namespace CatSprites
{
    const Sprite ClassicIdle = {
        "..B..........B..", ".BPB........BPB.", ".BBB........BBB.", ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.", ".BBYYBBBBBBYYBB.", ".BBYYBBBBBBYYBB.", ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..", "...BBBBWWBBBB...", "..BBBBBWWBBBBB..", ".BBBBBBWWBBBBBB.",
        ".BBBBBBBBBBBBBB.", ".BBBBBBBBBBBBBB.", "..WW..BBBB..WW..", "..WW..BBBB..WW.."};
    const Sprite ClassicWalk = {
        "..B..........B..", ".BPB........BPB.", ".BBB........BBB.", ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.", ".BBYYBBBBBBYYBB.", ".BBYYBBBBBBYYBB.", ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..", "...BBBBWWBBBB...", "..BBBBBWWBBBBB..", ".BBBBBBWWBBBBBB.",
        ".BBBBBBBBBBBBBB.", "..BBBBBBBBBBBB..", ".WW....BB....WW.", "................"};
    const Sprite ClassicBlink = {
        "..B..........B..", ".BPB........BPB.", ".BBB........BBB.", ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.", ".BBBBBBBBBBBBBB.", ".BBBBBBBBBBBBBB.", ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..", "...BBBBWWBBBB...", "..BBBBBWWBBBBB..", ".BBBBBBWWBBBBBB.",
        ".BBBBBBBBBBBBBB.", ".BBBBBBBBBBBBBB.", "..WW..BBBB..WW..", "..WW..BBBB..WW.."};
    const Sprite ClassicJump = {
        "..B..........B..", ".BPB........BPB.", ".BBB........BBB.", ".BBBBBBBBBBBBBB.",
        ".BBYYBBBBBBYYBB.", ".BBYYBBBBBBYYBB.", ".BBBBBBPPBBBBBB.", "..BBBBBBBBBBBB..",
        "...BBBBWWBBBB...", "..BBBBBWWBBBBB..", ".BBBBBBWWBBBBBB.", ".BBBBBBBBBBBBBB.",
        "..WW.BBBBBB.WW..", "..WW..BBBB..WW..", "................", "................"};
    const Sprite ClassicFall = {
        "................", "..B..........B..", ".BPB........BPB.", ".BBB........BBB.",
        ".BBBBBBBBBBBBBB.", ".BBYYBBBBBBYYBB.", ".BBYYBBBBBBYYBB.", ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..", "...BBBBWWBBBB...", ".WWBBBBWWBBBBWW.", ".WWBBBBWWBBBBWW.",
        ".BBBBBBBBBBBBBB.", "..BBBBBBBBBBBB..", ".WW..........WW.", ".WW..........WW."};
    const Sprite ClassicClimb1 = {
        "..B..........B..", ".BPB........BPB.", ".BBB........BBB.", ".BBBBBBBBBBBBBB.",
        ".BBYYBBBBBBYYBB.", ".BBBBBBPPBBBBBB.", "..BBBBBBBBBBBB..", ".WWBBBBWWBBBB...",
        ".WWBBBBWWBBBBB..", "..BBBBBWWBBBBWW.", "..BBBBBBBBBBBWW.", "..BBBBBBBBBBBB..",
        "...BBBB..BBBB...", "..WW........WW..", "................", "................"};
    const Sprite ClassicClimb2 = {
        "..B..........B..", ".BPB........BPB.", ".BBB........BBB.", ".BBBBBBBBBBBBBB.",
        ".BBYYBBBBBBYYBB.", ".BBBBBBPPBBBBBB.", "..BBBBBBBBBBBB..", "...BBBBWWBBBBWW.",
        "..BBBBBWWBBBBWW.", ".WWBBBBWWBBBBB..", ".WWBBBBBBBBBBB..", "..BBBBBBBBBBBB..",
        "...BBBB..BBBB...", "....WW....WW....", "................", "................"};
    const Sprite ClassicGrabbed = {
        "....B......B....", "...BPB....BPB...", "...BBB....BBB...", "..BBBBBBBBBBBB..",
        "..BBBBBBBBBBBB..", "..BBYYBBBBYYBB..", "..BBBBBBBBBBBB..", "...BBBBPPBBBB...",
        "....BBBBBBBB....", "....BBBBWWBB....", "...BBBBBBWWBB...", "...BBBBBBWWBB...",
        "....BBBBBBBB....", ".....WW..WW.....", ".....WW..WW.....", "................"};
    const Sprite ClassicSleep = {
        "................", "................", "................", "................",
        "................", "................", "................", "...B......B.....",
        "..BPB....BPB....", "..BBBBBBBBBBB...", ".BBBBBBBBBBBBB..", ".BBBBBBPPBBBBBB.",
        ".BBBBBBBBWWBBBB.", ".BBBBBBBBWWBBBB.", "..BBBBBBBBBBBB..", "...WWWWWWWWWW..."};
    const Sprite YarnBall = {
        "..RRRR..", ".RRRRRR.", "RRDRRDRR", "RRRRDRRR", "RRRDRRRR", "RRDRRDRR", ".RRRRRR.", "..RRRR.."};
    const Sprite Trampoline = {
        "................",
        "................",
        "................",
        "................",
        "................",
        "................",
        "................",
        "................",
        "................",
        ".WWWWWWWWWWWWWW.",
        "WBBBBBBBBBBBBBBW",
        ".WWWWWWWWWWWWWW.",
        "..S..S....S..S..",
        ".S....S..S....S.",
        "SS....SSSS....SS",
        "................"};
    const Sprite Heart = {
        ".RR.RR.", "RRRRRRR", "RRRRRRR", ".RRRRR.", "..RRR..", "...R..."};
}

inline const std::vector<CatSkinSet> &getAllSkinSets()
{
    static const std::vector<CatSkinSet> sets = {
        {"Classic", &CatSprites::ClassicIdle, &CatSprites::ClassicWalk, &CatSprites::ClassicBlink, &CatSprites::ClassicJump, &CatSprites::ClassicFall, &CatSprites::ClassicClimb1, &CatSprites::ClassicClimb2, &CatSprites::ClassicGrabbed, &CatSprites::ClassicSleep},
        {"Royal", &SkinRoyal::Idle, &SkinRoyal::Walk, &SkinRoyal::Blink, &SkinRoyal::Jump, &SkinRoyal::Fall, &SkinRoyal::Climb1, &SkinRoyal::Climb2, &SkinRoyal::Grabbed, &SkinRoyal::Sleep},
        {"Cyber", &SkinCyber::Idle, &SkinCyber::Walk, &SkinCyber::Blink, &SkinCyber::Jump, &SkinCyber::Fall, &SkinCyber::Climb1, &SkinCyber::Climb2, &SkinCyber::Grabbed, &SkinCyber::Sleep},
        {"Ninja", &SkinNinja::Idle, &SkinNinja::Walk, &SkinNinja::Blink, &SkinNinja::Jump, &SkinNinja::Fall, &SkinNinja::Climb1, &SkinNinja::Climb2, &SkinNinja::Grabbed, &SkinNinja::Sleep},
        {"Realism", &SkinRealistic::Idle, &SkinRealistic::Walk, &SkinRealistic::Blink, &SkinRealistic::Jump, &SkinRealistic::Fall, &SkinRealistic::Climb1, &SkinRealistic::Climb2, &SkinRealistic::Grabbed, &SkinRealistic::Sleep},
        {"Astro", &SkinAstro::Idle, &SkinAstro::Walk, &SkinAstro::Blink, &SkinAstro::Jump, &SkinAstro::Fall, &SkinAstro::Climb1, &SkinAstro::Climb2, &SkinAstro::Grabbed, &SkinAstro::Sleep},
        {"Wizard", &SkinWizard::Idle, &SkinWizard::Walk, &SkinWizard::Blink, &SkinWizard::Jump, &SkinWizard::Fall, &SkinWizard::Climb1, &SkinWizard::Climb2, &SkinWizard::Grabbed, &SkinWizard::Sleep},
        {"Pirate", &SkinPirate::Idle, &SkinPirate::Walk, &SkinPirate::Blink, &SkinPirate::Jump, &SkinPirate::Fall, &SkinPirate::Climb1, &SkinPirate::Climb2, &SkinPirate::Grabbed, &SkinPirate::Sleep},
        {"Winter", &SkinWinter::Idle, &SkinWinter::Walk, &SkinWinter::Blink, &SkinWinter::Jump, &SkinWinter::Fall, &SkinWinter::Climb1, &SkinWinter::Climb2, &SkinWinter::Grabbed, &SkinWinter::Sleep},
        {"Party", &SkinParty::Idle, &SkinParty::Walk, &SkinParty::Blink, &SkinParty::Jump, &SkinParty::Fall, &SkinParty::Climb1, &SkinParty::Climb2, &SkinParty::Grabbed, &SkinParty::Sleep}};
    return sets;
}

inline int getSkinCount()
{
    return (int)getAllSkinSets().size();
}

inline const CatSkinSet &getSkinSet(int index)
{
    const auto &sets = getAllSkinSets();
    int safeIdx = ((index % (int)sets.size()) + (int)sets.size()) % (int)sets.size();
    return sets[safeIdx];
}

inline CatPalette getRandomNaturalPalette(std::mt19937 &rng)
{
    static const std::vector<CatPalette> palettes = {
        {"Tuxedo", {35, 35, 45}, {245, 245, 250}, {100, 255, 100}},
        {"Ginger", {230, 125, 45}, {255, 238, 210}, {90, 225, 110}},
        {"British", {130, 135, 145}, {195, 200, 210}, {255, 190, 40}},
        {"Snow", {240, 240, 245}, {255, 255, 255}, {80, 195, 255}},
        {"Siamese", {225, 205, 175}, {85, 65, 55}, {90, 200, 255}},
        {"Chocolate", {105, 65, 45}, {235, 215, 195}, {130, 235, 90}},
        {"Peach", {245, 175, 115}, {255, 250, 240}, {110, 235, 110}}};
    std::uniform_int_distribution<size_t> dist(0, palettes.size() - 1);
    return palettes[dist(rng)];
}

inline void drawCatSprite(GhostOverlay &screen, int startX, int startY, int scale, bool flipX, const Sprite &sprite, const CatPalette &pal, uint8_t alpha)
{
    int h = (int)sprite.size();
    int w = (int)sprite[0].size();

    for (int y = 0; y < h; ++y)
    {
        for (int x = 0; x < w; ++x)
        {
            int srcX = flipX ? (w - 1 - x) : x;
            char c = sprite[y][srcX];
            if (c == '.')
                continue;

            uint8_t r = 0, g = 0, b = 0;
            if (c == 'B')
            {
                r = pal.body.r;
                g = pal.body.g;
                b = pal.body.b;
            }
            else if (c == 'W')
            {
                r = pal.accent.r;
                g = pal.accent.g;
                b = pal.accent.b;
            }
            else if (c == 'P')
            {
                r = 255;
                g = 130;
                b = 160;
            }
            else if (c == 'Y')
            {
                r = pal.eyes.r;
                g = pal.eyes.g;
                b = pal.eyes.b;
            }
            else if (c == 'R')
            {
                r = 240;
                g = 45;
                b = 75;
            }
            else if (c == 'D')
            {
                r = 160;
                g = 20;
                b = 45;
            }
            else if (c == 'G')
            {
                r = 255;
                g = 215;
                b = 40;
            }
            else if (c == 'L')
            {
                r = 60;
                g = 235;
                b = 255;
            }
            else if (c == 'C')
            {
                r = 30;
                g = 35;
                b = 45;
            }
            else if (c == 'S')
            {
                r = (uint8_t)(pal.body.r * 0.65f);
                g = (uint8_t)(pal.body.g * 0.65f);
                b = (uint8_t)(pal.body.b * 0.65f);
            }
            else if (c == 'H')
            {
                r = (uint8_t)std::min(255, int(pal.body.r * 1.25f) + 25);
                g = (uint8_t)std::min(255, int(pal.body.g * 1.25f) + 25);
                b = (uint8_t)std::min(255, int(pal.body.b * 1.25f) + 25);
            }
            else if (c == 'K')
            {
                r = 20;
                g = 20;
                b = 25;
            }
            else if (c == 'M')
            {
                r = 135;
                g = 60;
                b = 220;
            } // Фиолетовая шляпа волшебника
            else if (c == 'E')
            {
                r = 25;
                g = 25;
                b = 32;
            } // Пиратская треуголка и повязка

            screen.drawRect(startX + x * scale, startY + y * scale, scale, scale, r, g, b, true, alpha);
        }
    }
}
