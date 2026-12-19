#pragma once
#include <vector>
#include <string>

using Sprite = std::vector<std::string>;

namespace SkinPirate
{
    const Sprite Idle = {
        "...EEEEEEEEEE...",
        ".EEEEEGEEEEEEEE.",
        "EEEEEEEEEEEEEEEE",
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        ".BBYYBBBBBEEEEB.",
        ".BBYYBBBBBEEEEB.",
        ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..",
        "...BBBBWWBBBB...",
        "..BBBBBWWBBBBB..",
        ".BBBBBBWWBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        "..WW..BBBB..WW..",
        "..WW..BBBB..WW.."};

    const Sprite Walk = {
        "...EEEEEEEEEE...",
        ".EEEEEGEEEEEEEE.",
        "EEEEEEEEEEEEEEEE",
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        ".BBYYBBBBBEEEEB.",
        ".BBYYBBBBBEEEEB.",
        ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..",
        "...BBBBWWBBBB...",
        "..BBBBBWWBBBBB..",
        ".BBBBBBWWBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        "..BBBBBBBBBBBB..",
        ".WW....BB....WW.",
        "................"};

    const Sprite Blink = {
        "...EEEEEEEEEE...",
        ".EEEEEGEEEEEEEE.",
        "EEEEEEEEEEEEEEEE",
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBEEEEB.",
        ".BBBBBBBBBEEEEB.",
        ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..",
        "...BBBBWWBBBB...",
        "..BBBBBWWBBBBB..",
        ".BBBBBBWWBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        "..WW..BBBB..WW..",
        "..WW..BBBB..WW.."};

    const Sprite Jump = {
        "...EEEEEEEEEE...",
        ".EEEEEGEEEEEEEE.",
        "EEEEEEEEEEEEEEEE",
        ".BBBBBBBBBBBBBB.",
        ".BBYYBBBBBEEEEB.",
        ".BBYYBBBBBEEEEB.",
        ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..",
        "...BBBBWWBBBB...",
        "..BBBBBWWBBBBB..",
        ".BBBBBBWWBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        "..WW.BBBBBB.WW..",
        "..WW..BBBB..WW..",
        "................",
        "................"};

    const Sprite Fall = {
        "...EEEEEEEEEE...",
        ".EEEEEGEEEEEEEE.",
        "EEEEEEEEEEEEEEEE",
        ".BBBBBBBBBBBBBB.",
        ".BBYYBBBBBEEEEB.",
        ".BBYYBBBBBEEEEB.",
        ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..",
        "...BBBBWWBBBB...",
        ".WWBBBBWWBBBBWW.",
        ".WWBBBBWWBBBBWW.",
        ".BBBBBBBBBBBBBB.",
        "..BBBBBBBBBBBB..",
        ".WW..........WW.",
        ".WW..........WW.",
        "................"};

    const Sprite Climb1 = {
        "...EEEEEEEEEE...",
        ".EEEEEGEEEEEEEE.",
        "EEEEEEEEEEEEEEEE",
        ".BBBBBBBBBBBBBB.",
        ".BBYYBBBBBEEEEB.",
        ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..",
        ".WWBBBBWWBBBB...",
        ".WWBBBBWWBBBBB..",
        "..BBBBBWWBBBBWW.",
        "..BBBBBBBBBBBWW.",
        "..BBBBBBBBBBBB..",
        "...BBBB..BBBB...",
        "..WW........WW..",
        "................",
        "................"};

    const Sprite Climb2 = {
        "...EEEEEEEEEE...",
        ".EEEEEGEEEEEEEE.",
        "EEEEEEEEEEEEEEEE",
        ".BBBBBBBBBBBBBB.",
        ".BBYYBBBBBEEEEB.",
        ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..",
        "...BBBBWWBBBBWW.",
        "..BBBBBWWBBBBWW.",
        ".WWBBBBWWBBBBB..",
        ".WWBBBBBBBBBBB..",
        "..BBBBBBBBBBBB..",
        "...BBBB..BBBB...",
        "....WW....WW....",
        "................",
        "................"};

    const Sprite Grabbed = {
        "....EEEEEEEE....",
        "...EEEEGEEEEE...",
        "..EEEEEEEEEEEE..",
        "..BBBBBBBBBBBB..",
        "..BBBBBBBBBBBB..",
        "..BBYYBBBBEEEE..",
        "..BBBBBBBBBBBB..",
        "...BBBBPPBBBB...",
        "....BBBBBBBB....",
        "....BBBBWWBB....",
        "...BBBBBBWWBB...",
        "...BBBBBBWWBB...",
        "....BBBBBBBB....",
        ".....WW..WW.....",
        ".....WW..WW.....",
        "................"};

    const Sprite Sleep = {
        "................",
        "................",
        "................",
        "................",
        "................",
        "....EEEEEEEE....",
        "...EEEEGEEEEE...",
        "..EEEEEEEEEEEE..",
        "..BBBBBBBBBBB...",
        ".BBBBBBBBBBBBB..",
        ".BBBBBBPPBBBBBB.",
        ".BBBBBBBBWWBBBB.",
        ".BBBBBBBBWWBBBB.",
        "..BBBBBBBBBBBB..",
        "...WWWWWWWWWW...",
        "................"};
}
