#pragma once
#include <vector>
#include <string>

using Sprite = std::vector<std::string>;

namespace SkinWinter
{
    const Sprite Idle = {
        "......WWWW......",
        ".....RRRRRR.....",
        "....RRRRRRRR....",
        "...WWWWWWWWWW...",
        "..B.BBBBBBBB.B..",
        ".BPBBBBBBBBBBPB.",
        ".BBYYBBBBBBYYBB.",
        ".BBBBBBPPBBBBBB.",
        "..RWRWRWRWRWRW..",
        "..WRWRWRWRWRWR..",
        "..BBBBBWW.RW.B..",
        ".BBBBBBWW.WR.BB.",
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        "..WW..BBBB..WW..",
        "..WW..BBBB..WW.."};

    const Sprite Walk = {
        "......WWWW......",
        ".....RRRRRR.....",
        "....RRRRRRRR....",
        "...WWWWWWWWWW...",
        "..B.BBBBBBBB.B..",
        ".BPBBBBBBBBBBPB.",
        ".BBYYBBBBBBYYBB.",
        ".BBBBBBPPBBBBBB.",
        "..RWRWRWRWRWRW..",
        "..WRWRWRWRWRWR..",
        "..BBBBBWW.RW.B..",
        ".BBBBBBWW.WR.BB.",
        ".BBBBBBBBBBBBBB.",
        "..BBBBBBBBBBBB..",
        ".WW....BB....WW.",
        "................"};

    const Sprite Blink = {
        "......WWWW......",
        ".....RRRRRR.....",
        "....RRRRRRRR....",
        "...WWWWWWWWWW...",
        "..B.BBBBBBBB.B..",
        ".BPBBBBBBBBBBPB.",
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBPPBBBBBB.",
        "..RWRWRWRWRWRW..",
        "..WRWRWRWRWRWR..",
        "..BBBBBWW.RW.B..",
        ".BBBBBBWW.WR.BB.",
        ".BBBBBBBBBBBBBB.",
        ".BBBBBBBBBBBBBB.",
        "..WW..BBBB..WW..",
        "..WW..BBBB..WW.."};

    const Sprite Jump = {
        "......WWWW......",
        ".....RRRRRR.....",
        "....RRRRRRRR....",
        "...WWWWWWWWWW...",
        "..B.BBBBBBBB.B..",
        ".BBYYBBBBBBYYBB.",
        ".BBBBBBPPBBBBBB.",
        "..RWRWRWRWRWRW..",
        "..WRWRWRWRWRWR..",
        "..BBBBBWW.RW.B..",
        ".BBBBBBWW.WR.BB.",
        ".BBBBBBBBBBBBBB.",
        "..WW.BBBBBB.WW..",
        "..WW..BBBB..WW..",
        "................",
        "................"};

    const Sprite Fall = {
        "......WWWW......",
        ".....RRRRRR.....",
        "....RRRRRRRR....",
        "...WWWWWWWWWW...",
        "..B.BBBBBBBB.B..",
        ".BBYYBBBBBBYYBB.",
        ".BBBBBBPPBBBBBB.",
        "..RWRWRWRWRWRW..",
        ".WWRWRWRWRWRWRW.",
        ".WWBBBBWW.RW.WW.",
        ".BBBBBBWW.WR.BB.",
        "..BBBBBBBBBBBB..",
        ".WW..........WW.",
        ".WW..........WW.",
        "................",
        "................"};

    const Sprite Climb1 = {
        "......WWWW......",
        ".....RRRRRR.....",
        "....RRRRRRRR....",
        "...WWWWWWWWWW...",
        "..B.BBBBBBBB.B..",
        ".BBYYBBBBBBYYBB.",
        ".BBBBBBPPBBBBBB.",
        "..RWRWRWRWRWRW..",
        ".WWWRWRWRWRWRW..",
        ".WWBBBBWW.RW..B.",
        "..BBBBBWW.WR.WW.",
        "..BBBBBBBBBBBWW.",
        "...BBBB..BBBB...",
        "..WW........WW..",
        "................",
        "................"};

    const Sprite Climb2 = {
        "......WWWW......",
        ".....RRRRRR.....",
        "....RRRRRRRR....",
        "...WWWWWWWWWW...",
        "..B.BBBBBBBB.B..",
        ".BBYYBBBBBBYYBB.",
        ".BBBBBBPPBBBBBB.",
        "..RWRWRWRWRWRW..",
        "...WRWRWRWRWRWW.",
        "..BBBBBWW.RW.WW.",
        ".WWBBBBWW.WR..B.",
        ".WWBBBBBBBBBBBB.",
        "...BBBB..BBBB...",
        "....WW....WW....",
        "................",
        "................"};

    const Sprite Grabbed = {
        "......WWWW......",
        ".....RRRRRR.....",
        "....RRRRRRRR....",
        "...WWWWWWWWWW...",
        "...B.BBBBBB.B...",
        "..BBYYBBBBYYBB..",
        "..BBBBBBBBBBBB..",
        "...BBBBPPBBBB...",
        "....RWRWRWRW....",
        "....WRWRWRWR....",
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
        "......WWWW......",
        ".....RRRRRR.....",
        "....RRRRRRRR....",
        "...WWWWWWWWWW...",
        "..BBBBBBBBBBB...",
        ".BBBBBBBBBBBBB..",
        ".BBBBBBPPBBBBBB.",
        ".RWRWRWRWRWRWRB.",
        ".WRWRWRWRWRWRBB.",
        "..BBBBBBBBBBBB..",
        "...WWWWWWWWWW..."};
}
