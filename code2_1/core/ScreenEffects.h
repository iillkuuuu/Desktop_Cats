#pragma once
#include "GhostOverlay.h"
#include <vector>
#include <string>
#include <random>
#include <cmath>
#include <algorithm>

enum class EffectMode
{
    None = 0,
    Snow = 1,
    Party = 2,
    Snowdrifts = 3
};

struct ScreenParticle
{
    float x = 0.0f;
    float y = 0.0f;
    float velX = 0.0f;
    float velY = 0.0f;
    int size = 4;
    int landedTimer = 0; // Сколько кадров лежит на окне
    uint8_t r = 255, g = 255, b = 255;
    float phase = 0.0f;
};

class ScreenEffects
{
private:
    std::vector<ScreenParticle> particles;
    EffectMode currentMode = EffectMode::None;
    std::vector<float> snowHeightMap;
    int mapWidth = 0;

public:
    bool dayNightEnabled = false;
    float dayNightSpeed = 1.0f;
    bool showCelestials = true;
    float dayPhase = 0.0f;

    void drawDayNightLayer(GhostOverlay &screen, int primaryLeft, int primaryTop, int primaryW, int primaryH)
    {
        if (!dayNightEnabled)
            return;

        dayPhase += 0.0004f * dayNightSpeed;
        if (dayPhase > 6.283185f)
            dayPhase -= 6.283185f;

        float nightFactor = std::max(0.0f, std::sin(dayPhase));
        uint8_t darkness = (uint8_t)(nightFactor * 135.0f);
        if (darkness > 0)
        {
            screen.drawRect(screen.getLeft(), screen.getTop(), screen.getWidth(), screen.getHeight(), 10, 15, 45, true, darkness);
        }

        if (showCelestials)
        {
            bool isNight = (std::sin(dayPhase) > 0.0f);
            float localPhase = isNight ? dayPhase : (dayPhase - 3.141592f);
            float progress = std::max(0.0f, std::min(1.0f, localPhase / 3.141592f));

            int cx = primaryLeft - 40 + (int)(progress * (primaryW + 80));
            float arc = std::sin(progress * 3.141592f);
            int cy = primaryTop + 140 - (int)(arc * 100.0f);

            if (!isNight)
            {
                screen.drawCircle(cx, cy, 26, 255, 220, 60, true, 65);
                screen.drawCircle(cx, cy, 18, 255, 235, 90, true, 245);
            }
            else
            {
                screen.drawCircle(cx, cy, 22, 180, 200, 255, true, 50);
                screen.drawCircle(cx, cy, 15, 225, 230, 245, true, 240);
                screen.drawCircle(cx - 4, cy - 3, 3, 185, 190, 210, true, 200);
                screen.drawCircle(cx + 5, cy + 4, 2, 185, 190, 210, true, 200);
            }
        }
    }

private:
    void spawnSnowflake(int screenW, bool atTop, std::mt19937 &rng)
    {
        ScreenParticle p;
        p.x = (float)(rng() % std::max(1, screenW));
        p.y = atTop ? -(float)(rng() % 40) : (float)(rng() % 900);
        p.size = (rng() % 3 == 0) ? 6 : 4;
        p.velY = 1.2f + (rng() % 20) * 0.1f;
        p.velX = 0.0f;
        p.r = 235;
        p.g = 245;
        p.b = 255;
        p.phase = (rng() % 628) * 0.01f;
        particles.push_back(p);
    }

    void spawnConfetti(int screenW, bool atTop, std::mt19937 &rng)
    {
        static const uint8_t palette[6][3] = {
            {255, 70, 95}, {255, 215, 45}, {75, 225, 255}, {175, 85, 255}, {95, 245, 130}, {255, 140, 50}};
        ScreenParticle p;
        p.x = (float)(rng() % std::max(1, screenW));
        p.y = atTop ? -(float)(rng() % 40) : (float)(rng() % 900);
        p.size = (rng() % 2 == 0) ? 6 : 5;
        p.velY = 2.0f + (rng() % 25) * 0.1f;
        p.velX = ((int)(rng() % 21) - 10) * 0.15f;
        int cIdx = rng() % 6;
        p.r = palette[cIdx][0];
        p.g = palette[cIdx][1];
        p.b = palette[cIdx][2];
        p.phase = (rng() % 628) * 0.01f;
        particles.push_back(p);
    }

public:
    EffectMode getMode() const { return currentMode; }

    std::string getModeName() const
    {
        if (currentMode == EffectMode::Snow)
            return "Snow";
        if (currentMode == EffectMode::Party)
            return "Party";
        if (currentMode == EffectMode::Snowdrifts)
            return "Snowdrifts";
        return "OFF";
    }

    void setMode(EffectMode mode, int screenW, std::mt19937 &rng)
    {
        currentMode = mode;
        particles.clear();
        if (mode == EffectMode::Snow)
        {
            for (int i = 0; i < 140; ++i)
                spawnSnowflake(screenW, false, rng);
        }
        else if (mode == EffectMode::Snowdrifts)
        {
            snowHeightMap.clear();
            mapWidth = 0;
            for (int i = 0; i < 55; ++i)
                spawnSnowflake(screenW, false, rng);
        }
        else if (mode == EffectMode::Party)
        {
            for (int i = 0; i < 110; ++i)
                spawnConfetti(screenW, false, rng);
        }
    }

    template <typename BoxVec, typename CatVec, typename OccFn>
    void updateAndDraw(GhostOverlay &screen, const BoxVec &boxes, CatVec &cats, int catSize, float jumpPower, int animTimer, float mouseVelX, std::mt19937 &rng, OccFn isVisibleFn)
    {
        if (currentMode == EffectMode::None)
            return;

        int screenL = screen.getLeft();
        int screenT = screen.getTop();
        int screenW = screen.getWidth();
        int screenH = screen.getHeight();
        int screenR = screenL + screenW;
        int screenB = screenT + screenH;
        float wind = std::max(-2.5f, std::min(2.5f, mouseVelX * 0.08f));

        if (currentMode == EffectMode::Snowdrifts)
        {
            int cols = std::max(1, screenW / 4);
            if ((int)snowHeightMap.size() != cols)
            {
                snowHeightMap.assign(cols, 0.0f);
                mapWidth = screenW;
            }
            // Плавное таяние (~3 минуты при 60 FPS: 32px / 10800 кадров)
            for (float &h : snowHeightMap)
            {
                if (h > 0.0f)
                    h = std::max(0.0f, h - 0.003f);
            }
        }

        // 1. Взаимодействие котиков с эффектами
        if (currentMode == EffectMode::Party)
        {
            // На вечеринке котики периодически подтанцовывают и выпускают музыкальные нотки!
            for (size_t i = 0; i < cats.size(); ++i)
            {
                auto &c = cats[i];
                if (c.isSleeping)
                    continue;
                int beat = (animTimer + c.animOffset) % 90;
                if (beat == 0 && c.onGround && std::abs(c.velX) < 0.5f)
                {
                    c.velY = jumpPower * 0.55f;
                    c.onGround = false;
                    c.facingRight = !c.facingRight;
                }
                // Плавающие пиксельные нотки над котиками (без проблем с кодировкой)
                int noteCycle = (animTimer + c.animOffset * 3) % 70;
                if (noteCycle < 55)
                {
                    int nx = (int)(c.x + catSize * 0.35f + std::sin(noteCycle * 0.15f) * 8.0f);
                    int ny = (int)(c.y - 14 - noteCycle * 0.5f);
                    uint8_t nAlpha = (uint8_t)(240 - noteCycle * 3);
                    int ps = 2; // Размер пикселя нотки

                    // Рисуем пиксельную ноту ♪ (шляпка, ножка и флажок)
                    screen.drawRect(nx, ny + 4 * ps, 2 * ps, 2 * ps, 255, 220, 90, true, nAlpha);
                    screen.drawRect(nx + 2 * ps, ny, ps, 5 * ps, 255, 220, 90, true, nAlpha);
                    screen.drawRect(nx + 3 * ps, ny + ps, ps, ps, 255, 220, 90, true, nAlpha);
                }
            }
        }

        // 2. Физика и отрисовка частиц (снег и конфетти)
        for (size_t i = 0; i < particles.size(); ++i)
        {
            ScreenParticle &p = particles[i];

            if (p.landedTimer > 0)
            {
                p.landedTimer--;

                // В режиме снега: если котик пробегает по сугробу на окне, снег разлетается брызгами из-под лап!
                if (currentMode == EffectMode::Snow)
                {
                    for (auto &c : cats)
                    {
                        if (std::abs(c.velX) > 1.0f &&
                            p.x >= c.x && p.x <= c.x + catSize &&
                            std::abs((c.y + catSize) - p.y) < 12.0f)
                        {
                            p.landedTimer = 0;
                            p.velY = -2.5f - (rng() % 20) * 0.1f;
                            p.velX = (c.velX > 0 ? -1.0f : 1.0f) * (1.5f + (rng() % 20) * 0.1f);
                            break;
                        }
                    }
                }

                if (p.landedTimer == 0 && p.velY >= 0.0f)
                {
                    // Таем и спавнимся заново сверху
                    p.y = -10.0f;
                    p.x = (float)(rng() % std::max(1, screenW));
                    p.velY = (currentMode == EffectMode::Snow) ? (1.2f + (rng() % 20) * 0.1f) : (2.0f + (rng() % 25) * 0.1f);
                    p.velX = 0.0f;
                }
            }
            else
            {
                p.phase += 0.05f;
                float sway = std::sin(p.phase) * (currentMode == EffectMode::Snow ? 0.6f : 1.4f);
                p.x += p.velX + sway + wind;
                p.y += p.velY;
                if (p.velY < 1.2f)
                    p.velY += 0.15f; // Гравитация для подброшенного котиком снега

                if (p.x < 0)
                    p.x += screenW;
                if (p.x >= screenW)
                    p.x -= screenW;

                // Снежинка/конфетти попадает прямо на котика!
                bool hitCat = false;
                for (auto &c : cats)
                {
                    if (p.x >= c.x && p.x <= c.x + catSize && p.y >= c.y && p.y <= c.y + catSize * 0.5f)
                    {
                        if (currentMode == EffectMode::Snow && rng() % 25 == 0)
                        {
                            c.loveTimer = 35; // Котик радуется пойманной снежинке
                        }
                        p.y = -10.0f;
                        p.x = (float)(rng() % std::max(1, screenW));
                        hitCat = true;
                        break;
                    }
                }
                if (hitCat)
                    continue;

                // Оседание на заголовках открытых окон и панели задач
                if (p.velY > 0)
                {
                    for (const auto &b : boxes)
                    {
                        if (p.y >= b.top - 4 && p.y <= b.top + 6 && p.x >= b.left && p.x <= b.right)
                        {
                            if (!b.isFloor)
                            {
                                static HWND lastCheckedHwnd = nullptr;
                                static int lastBucketX = -99999;
                                static bool lastVisible = false;
                                int bucketX = ((int)p.x) >> 4; // Шаг 16 пикселей
                                if (b.hwnd != lastCheckedHwnd || bucketX != lastBucketX)
                                {
                                    lastCheckedHwnd = b.hwnd;
                                    lastBucketX = bucketX;
                                    lastVisible = isVisibleFn(b.hwnd, (int)p.x, b.top + 5);
                                }
                                if (!lastVisible)
                                    continue;
                            }

                            if (currentMode == EffectMode::Snowdrifts && !snowHeightMap.empty())
                            {
                                int col = std::max(0, std::min((int)snowHeightMap.size() - 1, ((int)p.x - screenL) / 4));
                                snowHeightMap[col] = std::min(32.0f, snowHeightMap[col] + 2.5f);
                                p.y = (float)(screenT - 10);
                                p.x = (float)(screenL + rng() % std::max(1, screenW));
                            }
                            else
                            {
                                p.y = (float)(b.top - p.size / 2);
                                p.landedTimer = (currentMode == EffectMode::Snow) ? (150 + rng() % 180) : (60 + rng() % 90);
                            }
                            break;
                        }
                    }
                }

                if (p.y > screenH)
                {
                    p.y = -10.0f;
                    p.x = (float)(rng() % std::max(1, screenW));
                }
            }

            uint8_t alpha = (currentMode == EffectMode::Snow) ? 210 : 230;
            screen.drawRect((int)p.x, (int)p.y, p.size, p.size, p.r, p.g, p.b, true, alpha);

            if (currentMode == EffectMode::Snowdrifts && !snowHeightMap.empty())
            {
                // 1. Котики разгребают сугробы лапами при беге и поднимают снежные брызги!
                for (const auto &cat : cats)
                {
                    if (std::abs(cat.velX) > 1.0f && cat.onGround)
                    {
                        int cStart = std::max(0, ((int)cat.x - screenL) / 4);
                        int cEnd = std::min((int)snowHeightMap.size() - 1, ((int)(cat.x + catSize) - screenL) / 4);
                        for (int c = cStart; c <= cEnd; ++c)
                        {
                            if (snowHeightMap[c] > 2.0f)
                            {
                                snowHeightMap[c] = std::max(0.0f, snowHeightMap[c] - 3.5f);
                                if (rng() % 3 == 0 && !particles.empty())
                                {
                                    ScreenParticle &sp = particles[rng() % particles.size()];
                                    sp.x = (float)(screenL + c * 4);
                                    sp.y = (float)(cat.y + catSize - 4);
                                    sp.velY = -2.5f - (rng() % 20) * 0.1f;
                                    sp.velX = (cat.velX > 0 ? -1.0f : 1.0f) * (1.5f + (rng() % 20) * 0.1f);
                                    sp.landedTimer = 0;
                                }
                            }
                        }
                    }
                }

                // 2. Кэшируем карту высот видимых поверхностей раз в 6 кадров (шаг 32px) для стабильных 60 FPS
                int cols = (int)snowHeightMap.size();
                static std::vector<int> cachedSurfaceMap;
                static int surfaceRefreshTimer = 0;

                if ((int)cachedSurfaceMap.size() != cols || surfaceRefreshTimer-- <= 0)
                {
                    cachedSurfaceMap.assign(cols, 999999);
                    surfaceRefreshTimer = 6; // Обновляем 10 раз в секунду

                    for (int c = 0; c < cols; c += 8)
                    {
                        int px = screenL + c * 4;
                        int topY = 999999;
                        for (const auto &b : boxes)
                        {
                            if (px >= b.left && px <= b.right && b.top < topY)
                            {
                                if (b.isFloor || isVisibleFn(b.hwnd, px + 2, b.top + 5))
                                    topY = b.top;
                            }
                        }
                        for (int k = 0; k < 8 && (c + k) < cols; ++k)
                            cachedSurfaceMap[c + k] = topY;
                    }
                }

                for (int c = 0; c < cols; ++c)
                {
                    int h = (int)snowHeightMap[c];
                    int topY = cachedSurfaceMap[c];
                    if (h > 0 && topY < 999999)
                    {
                        int px = screenL + c * 4;
                        screen.drawRect(px, topY - h, 4, h, 235, 245, 255, true, 255);
                        screen.drawRect(px, topY - h, 4, 2, 255, 255, 255, true, 255);
                    }
                }
            }
        }
    }
};
