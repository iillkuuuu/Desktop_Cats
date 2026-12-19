#pragma once
#include <vector>
#include <string>

using Sprite = std::vector<std::string>;

namespace SkinRoyal
{
    const Sprite Idle = {
        "....G..G..G.....",
        "....GGGGGGG.....",
        "..B.GGLGLGG..B..",
        ".BPB........BPB.",
        ".BBB........BBB.",
        ".BBBBBBBBBBBBBB.",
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
        "....G..G..G.....",
        "....GGGGGGG.....",
        "..B.GGLGLGG..B..",
        ".BPB........BPB.",
        ".BBB........BBB.",
        ".BBBBBBBBBBBBBB.",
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
        "....G..G..G.....",
        "....GGGGGGG.....",
        "..B.GGLGLGG..B..",
        ".BPB........BPB.",
        ".BBB........BBB.",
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
        "....G..G..G.....",
        "....GGGGGGG.....",
        "..B.GGLGLGG..B..",
        ".BPB........BPB.",
        ".BBB........BBB.",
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
        "....G..G..G.....",
        "..B.GGGGGGG..B..",
        ".BPBGGLGLGGBBPB.",
        ".BBBBBBBBBBBBBB.",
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
        "................",
        "................"};

    const Sprite Climb1 = {
        "....G..G..G.....",
        "..B.GGGGGGG..B..",
        ".BPBGGLGLGGBBPB.",
        ".BBBBBBBBBBBBBB.",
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
        "....G..G..G.....",
        "..B.GGGGGGG..B..",
        ".BPBGGLGLGGBBPB.",
        ".BBBBBBBBBBBBBB.",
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
        ".....G.G.G......",
        "....BGGGGGB.....",
        "...BPGLGLGPB....",
        "...BBBBBBBBB....",
        "..BBBBBBBBBBBB..",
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
        ".....G.G.G......",
        ".....GGGGG......",
        "...B.GLGLG.B....",
        "..BPB.....BPB...",
        "..BBBBBBBBBBB...",
        ".BBBBBBBBBBBBB..",
        ".BBBBBBPPBBBBBB.",
        ".BBBBBBBBWWBBBB.",
        ".BBBBBBBBWWBBBB.",
        "..BBBBBBBBBBBB..",
        "...WWWWWWWWWW..."};
}
