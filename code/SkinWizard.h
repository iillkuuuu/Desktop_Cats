#pragma once
#include <vector>
#include <string>

using Sprite = std::vector<std::string>;

namespace SkinWizard
{
    const Sprite Idle = {
        ".......M........",
        "......MMM.......",
        ".....MMGMM......",
        "....MMMMMMM.....",
        "..MMMMMMMMMMM...",
        ".BBYYBBBBBBYYBB.",
        ".BBYYBBBBBBYYBB.",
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
        ".......M........",
        "......MMM.......",
        ".....MMGMM......",
        "....MMMMMMM.....",
        "..MMMMMMMMMMM...",
        ".BBYYBBBBBBYYBB.",
        ".BBYYBBBBBBYYBB.",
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
        ".......M........",
        "......MMM.......",
        ".....MMGMM......",
        "....MMMMMMM.....",
        "..MMMMMMMMMMM...",
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.",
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
        ".......M........",
        "......MMM.......",
        ".....MMGMM......",
        "....MMMMMMM.....",
        "..MMMMMMMMMMM...",
        ".BBYYBBBBBBYYBB.",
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
        ".......M........",
        "......MMM.......",
        ".....MMGMM......",
        "....MMMMMMM.....",
        "..MMMMMMMMMMM...",
        ".BBYYBBBBBBYYBB.",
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
        ".......M........",
        "......MMM.......",
        ".....MMGMM......",
        "....MMMMMMM.....",
        "..MMMMMMMMMMM...",
        ".BBYYBBBBBBYYBB.",
        ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..",
        ".WWBBBBWWBBBB...",
        ".WWBBBBWWBBBBB..",
        "..BBBBBWWBBBBWW.",
        "..BBBBBBBBBBBWW.",
        "..BBBBBBBBBBBB..",
        "...BBBB..BBBB...",
        "..WW........WW..",
        "................"};

    const Sprite Climb2 = {
        ".......M........",
        "......MMM.......",
        ".....MMGMM......",
        "....MMMMMMM.....",
        "..MMMMMMMMMMM...",
        ".BBYYBBBBBBYYBB.",
        ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..",
        "...BBBBWWBBBBWW.",
        "..BBBBBWWBBBBWW.",
        ".WWBBBBWWBBBBB..",
        ".WWBBBBBBBBBBB..",
        "..BBBBBBBBBBBB..",
        "...BBBB..BBBB...",
        "....WW....WW....",
        "................"};

    const Sprite Grabbed = {
        ".......M........",
        "......MMM.......",
        ".....MMGMM......",
        "....MMMMMMM.....",
        "...MMMMMMMMM....",
        "..BBYYBBBBYYBB..",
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
        ".......M........",
        "......MMM.......",
        ".....MMGMM......",
        "....MMMMMMM.....",
        "..MMMMMMMMMMM...",
        ".BBBBBBBBBBBBB..",
        ".BBBBBBPPBBBBBB.",
        ".BBBBBBBBWWBBBB.",
        ".BBBBBBBBWWBBBB.",
        "..BBBBBBBBBBBB..",
        "...WWWWWWWWWW..."};
}
