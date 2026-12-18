#pragma once
#include <vector>
#include <string>

using Sprite = std::vector<std::string>;

namespace SkinCyber
{
    const Sprite Idle = {
        "..B..........B..",
        ".BPB........BPB.",
        ".BBB........BBB.",
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        "CCCCCCCCCCCCCCCC",
        "CLLLLCCBBCCLLLLC",
        ".CCCCBBPPBBCCCC.",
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
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        "CCCCCCCCCCCCCCCC",
        "CLLLLCCBBCCLLLLC",
        ".CCCCBBPPBBCCCC.",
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
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        "CCCCCCCCCCCCCCCC",
        "CCCCCCCCCCCCCCCC",
        ".CCCCBBPPBBCCCC.",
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
        ".BBBBBBBBBBBBBB.",
        "CCCCCCCCCCCCCCCC",
        "CLLLLCCBBCCLLLLC",
        ".CCCCBBPPBBCCCC.",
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
        ".BBBBBBBBBBBBBB.",
        "CCCCCCCCCCCCCCCC",
        "CLLLLCCBBCCLLLLC",
        ".CCCCBBPPBBCCCC.",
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
        ".BBBBBBBBBBBBBB.",
        "CCCCCCCCCCCCCCCC",
        "CLLLLCCBBCCLLLLC",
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
        ".BBBBBBBBBBBBBB.",
        "CCCCCCCCCCCCCCCC",
        "CLLLLCCBBCCLLLLC",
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
        "..BBBBBBBBBBBB..",
        "..BBBBBBBBBBBB..",
        ".CCCCCCCCCCCCCC.",
        ".CLLLLCBBCELLLC.",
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
        "..BBBBBBBBBBB...",
        ".CCCCCCCCCCCCCC.",
        ".CCCCBBPPBBCCCC.",
        ".BBBBBBBBWWBBBB.",
        ".BBBBBBBBWWBBBB.",
        "..BBBBBBBBBBBB..",
        "...WWWWWWWWWW..."};
}
