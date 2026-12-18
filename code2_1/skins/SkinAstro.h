#pragma once
#include <vector>
#include <string>

using Sprite = std::vector<std::string>;

namespace SkinAstro
{
    const Sprite Idle = {
        "....LLLLLLLL....",
        "..LLB......BLL..",
        ".L.BPB....BPB.L.",
        ".L.BBB....BBB.L.",
        "L..BBBBBBBBBB..L",
        "L..BBYYBBYYBB..L",
        "L..BBBBPPBBBB..L",
        ".L..BBBBBBBB..L.",
        ".LL.WWWWWWWW.LL.",
        "..LLWWWRRWWWLL..",
        "..WWWWWWWWWWWW..",
        ".WWWWWWWWWWWWWW.",
        ".WW.WWWWWWWW.WW.",
        ".WW.WWWWWWWW.WW.",
        "....SS....SS....",
        "................"};

    const Sprite Walk = {
        "....LLLLLLLL....",
        "..LLB......BLL..",
        ".L.BPB....BPB.L.",
        ".L.BBB....BBB.L.",
        "L..BBBBBBBBBB..L",
        "L..BBYYBBYYBB..L",
        "L..BBBBPPBBBB..L",
        ".L..BBBBBBBB..L.",
        ".LL.WWWWWWWW.LL.",
        "..LLWWWRRWWWLL..",
        "..WWWWWWWWWWWW..",
        ".WWWWWWWWWWWWWW.",
        "....WWWWWWWW....",
        "..SS..WWWW..SS..",
        "................",
        "................"};

    const Sprite Blink = {
        "....LLLLLLLL....",
        "..LLB......BLL..",
        ".L.BPB....BPB.L.",
        ".L.BBB....BBB.L.",
        "L..BBBBBBBBBB..L",
        "L..BBBBBBBBBB..L",
        "L..BBBBPPBBBB..L",
        ".L..BBBBBBBB..L.",
        ".LL.WWWWWWWW.LL.",
        "..LLWWWRRWWWLL..",
        "..WWWWWWWWWWWW..",
        ".WWWWWWWWWWWWWW.",
        ".WW.WWWWWWWW.WW.",
        ".WW.WWWWWWWW.WW.",
        "....SS....SS....",
        "................"};

    const Sprite Jump = {
        "....LLLLLLLL....",
        "..LLB......BLL..",
        ".L.BPB....BPB.L.",
        ".L.BBB....BBB.L.",
        "L..BBYYBBYYBB..L",
        "L..BBBBPPBBBB..L",
        ".L..BBBBBBBB..L.",
        ".LL.WWWWWWWW.LL.",
        "..LLWWWRRWWWLL..",
        "..WWWWWWWWWWWW..",
        ".WWWWWWWWWWWWWW.",
        ".SS.WWWWWWWW.SS.",
        ".SS...WWWW...SS.",
        "................",
        "................",
        "................"};

    const Sprite Fall = {
        "....LLLLLLLL....",
        "..LLB......BLL..",
        ".L.BPB....BPB.L.",
        ".L.BBB....BBB.L.",
        "L..BBYYBBYYBB..L",
        "L..BBBBPPBBBB..L",
        ".L..BBBBBBBB..L.",
        ".LL.WWWWWWWW.LL.",
        "SSLLWWWRRWWWLLSS",
        "SSWWWWWWWWWWWWSS",
        "..WWWWWWWWWWWW..",
        "...WWWWWWWWWW...",
        "..SS........SS..",
        "..SS........SS..",
        "................",
        "................"};

    const Sprite Climb1 = {
        "....LLLLLLLL....",
        "..LLB......BLL..",
        ".L.BPB....BPB.L.",
        ".L.BBB....BBB.L.",
        "L..BBYYBBYYBB..L",
        "L..BBBBPPBBBB..L",
        ".L..BBBBBBBB..L.",
        "SSLLWWWWWWWW.LL.",
        "SSLLWWWRRWWWLL..",
        "..WWWWWWWWWWWWSS",
        "..WWWWWWWWWWWWSS",
        "...WWWW..WWWW...",
        "..SS........SS..",
        "................",
        "................",
        "................"};

    const Sprite Climb2 = {
        "....LLLLLLLL....",
        "..LLB......BLL..",
        ".L.BPB....BPB.L.",
        ".L.BBB....BBB.L.",
        "L..BBYYBBYYBB..L",
        "L..BBBBPPBBBB..L",
        ".L..BBBBBBBB..L.",
        ".LL.WWWWWWWWLLSS",
        "..LLWWWRRWWWLLSS",
        "SSWWWWWWWWWWWW..",
        "SSWWWWWWWWWWWW..",
        "...WWWW..WWWW...",
        "....SS....SS....",
        "................",
        "................",
        "................"};

    const Sprite Grabbed = {
        "....LLLLLLLL....",
        "..LLB......BLL..",
        ".L.BPB....BPB.L.",
        ".L.BBB....BBB.L.",
        "L..BBYYBBYYBB..L",
        "L..BBBBPPBBBB..L",
        ".L..BBBBBBBB..L.",
        ".LL.WWWWWWWW.LL.",
        "..LLWWWRRWWWLL..",
        "...WWWWWWWWWW...",
        "...WWWWWWWWWW...",
        "....WWWWWWWW....",
        ".....SS..SS.....",
        ".....SS..SS.....",
        "................",
        "................"};

    const Sprite Sleep = {
        "................",
        "................",
        "................",
        "................",
        "................",
        "....LLLLLLLL....",
        "..LLB......BLL..",
        ".L.BPB....BPB.L.",
        "L..BBBBBBBBBB..L",
        "L..BBBBPPBBBB..L",
        ".L.WWWWWWWWWW.L.",
        ".LLWWWRRWWWWWLL.",
        "..LLWWWWWWWWLL..",
        "...WWWWWWWWWW...",
        "....SSSSSSSS....",
        "................"};
}
