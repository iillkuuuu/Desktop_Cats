#pragma once
#include <vector>
#include <string>

using Sprite = std::vector<std::string>;

namespace SkinParty
{
    const Sprite Idle = {
        ".......GG.......",
        "......MMMM......",
        "..B..LLLLLL..B..",
        ".BPB.RRRRRR.BPB.",
        ".BBBGGGGGGGGBBB.",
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
        ".......GG.......",
        "......MMMM......",
        "..B..LLLLLL..B..",
        ".BPB.RRRRRR.BPB.",
        ".BBBGGGGGGGGBBB.",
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
        ".......GG.......",
        "......MMMM......",
        "..B..LLLLLL..B..",
        ".BPB.RRRRRR.BPB.",
        ".BBBGGGGGGGGBBB.",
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
        ".......GG.......",
        "......MMMM......",
        "..B..LLLLLL..B..",
        ".BPB.RRRRRR.BPB.",
        ".BBBGGGGGGGGBBB.",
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
        ".......GG.......",
        "..B...MMMM...B..",
        ".BPB.LLLLLL.BPB.",
        ".BBB.RRRRRR.BBB.",
        ".BBBGGGGGGGGBBB.",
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
        ".......GG.......",
        "..B...MMMM...B..",
        ".BPB.LLLLLL.BPB.",
        ".BBB.RRRRRR.BBB.",
        ".BBBGGGGGGGGBBB.",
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
        ".......GG.......",
        "..B...MMMM...B..",
        ".BPB.LLLLLL.BPB.",
        ".BBB.RRRRRR.BBB.",
        ".BBBGGGGGGGGBBB.",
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
        ".......GG.......",
        "......MMMM......",
        "....BLLLLLLB....",
        "...BPRRRRRRPB...",
        "...BBGGGGGGGB...",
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
        ".......GG.......",
        "......MMMM......",
        ".....LLLLLL.....",
        "...B.RRRRRR.B...",
        "..BPBGGGGGGBPB..",
        "..BBBBBBBBBBB...",
        ".BBBBBBBBBBBBB..",
        ".BBBBBBPPBBBBBB.",
        ".BBBBBBBBWWBBBB.",
        ".BBBBBBBBWWBBBB.",
        "..BBBBBBBBBBBB..",
        "...WWWWWWWWWW..."};
}
