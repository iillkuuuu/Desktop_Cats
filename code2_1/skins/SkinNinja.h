#pragma once
#include <vector>
#include <string>

using Sprite = std::vector<std::string>;

namespace SkinNinja
{
    const Sprite Idle = {
        "..B..........B..",
        ".BPB........BPB.",
        ".BBB........BBB.",
        "RRRRRRRRRRRRRRRR",
        "RRDDDDDDDDDDDDRR",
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
        "..B..........B..",
        ".BPB........BPB.",
        ".BBB........BBB.",
        "RRRRRRRRRRRRRRRR",
        "RRDDDDDDDDDDDDRR",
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
        "..B..........B..",
        ".BPB........BPB.",
        ".BBB........BBB.",
        "RRRRRRRRRRRRRRRR",
        "RRDDDDDDDDDDDDRR",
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
        "..B..........B..",
        ".BPB........BPB.",
        ".BBB........BBB.",
        "RRRRRRRRRRRRRRRR",
        ".BBYYBBBBBBYYBB.",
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
        "................",
        "..B..........B..",
        ".BPB........BPB.",
        ".BBB........BBB.",
        "RRRRRRRRRRRRRRRR",
        ".BBYYBBBBBBYYBB.",
        ".BBYYBBBBBBYYBB.",
        ".BBBBBBPPBBBBBB.",
        "..BBBBBBBBBBBB..",
        "...BBBBWWBBBB...",
        ".WWBBBBWWBBBBWW.",
        ".WWBBBBWWBBBBWW.",
        ".BBBBBBBBBBBBBB.",
        "..BBBBBBBBBBBB..",
        ".WW..........WW.",
        ".WW..........WW."};

    const Sprite Climb1 = {
        "..B..........B..",
        ".BPB........BPB.",
        ".BBB........BBB.",
        "RRRRRRRRRRRRRRRR",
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
        "................",
        "................"};

    const Sprite Climb2 = {
        "..B..........B..",
        ".BPB........BPB.",
        ".BBB........BBB.",
        "RRRRRRRRRRRRRRRR",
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
        "................",
        "................"};

    const Sprite Grabbed = {
        "....B......B....",
        "...BPB....BPB...",
        "...BBB....BBB...",
        "..RRRRRRRRRRRR..",
        "..RRDDDDDDDDRR..",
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
        "................",
        "................",
        "...B......B.....",
        "..BPB....BPB....",
        "..RRRRRRRRRRR...",
        ".BBBBBBBBBBBBB..",
        ".BBBBBBPPBBBBBB.",
        ".BBBBBBBBWWBBBB.",
        ".BBBBBBBBWWBBBB.",
        "..BBBBBBBBBBBB..",
        "...WWWWWWWWWW..."};
}
