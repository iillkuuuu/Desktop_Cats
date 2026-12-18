#pragma once
#include <vector>
#include <string>

using Sprite = std::vector<std::string>;

namespace SkinRealistic
{
    const Sprite Idle = {
        ".B..........B...",
        ".BPB......BPB...",
        ".BSB......BSB...",
        ".BHHBBBBBBHHB...",
        ".BBBBBBBBBBBB...",
        ".BYKBBBBBBKYB...",
        ".BYKBBBBBBKYB...",
        ".WBBBBPPBBBBW...",
        "..WWWWWWWWWW..S.",
        "...BBWWWWBB..SS.",
        "..SBBWWWWBBS.S..",
        ".SSBBBBBBBBSS...",
        ".SSBBBBBBBBSS...",
        ".S.WW.BB.WW.....",
        "...WW.BB.WW.....",
        "................"};

    const Sprite Walk = {
        ".B..........B...",
        ".BPB......BPB...",
        ".BSB......BSB...",
        ".BHHBBBBBBHHB...",
        ".BBBBBBBBBBBB...",
        ".BYKBBBBBBKYB...",
        ".BYKBBBBBBKYB...",
        ".WBBBBPPBBBBW...",
        "..WWWWWWWWWW.S..",
        "...BBWWWWBB..SS.",
        "..SBBWWWWBBS.S..",
        ".SSBBBBBBBBSS...",
        ".S.BBBBBBBB.S...",
        "..WW..SS..WW....",
        "................",
        "................"};

    const Sprite Blink = {
        ".B..........B...",
        ".BPB......BPB...",
        ".BSB......BSB...",
        ".BHHBBBBBBHHB...",
        ".BBBBBBBBBBBB...",
        ".BKKBBBBBBKKB...",
        ".BBBBBBBBBBBB...",
        ".WBBBBPPBBBBW...",
        "..WWWWWWWWWW..S.",
        "...BBWWWWBB..SS.",
        "..SBBWWWWBBS.S..",
        ".SSBBBBBBBBSS...",
        ".SSBBBBBBBBSS...",
        ".S.WW.BB.WW.....",
        "...WW.BB.WW.....",
        "................"};

    const Sprite Jump = {
        ".B..........B...",
        ".BPB......BPB...",
        ".BSB......BSB...",
        ".BHHBBBBBBHHB...",
        ".BYKBBBBBBKYB...",
        ".BYKBBBBBBKYB...",
        ".WBBBBPPBBBBW...",
        "..WWWWWWWWWW....",
        "...BBWWWWBB.....",
        "..SBBWWWWBBS....",
        ".SSBBBBBBBBSS...",
        "..WW.BBBB.WW.S..",
        "..WW..SS..WW.SS.",
        "..............S.",
        "................",
        "................"};

    const Sprite Fall = {
        "..............S.",
        ".B..........B.SS",
        ".BPB......BPB.S.",
        ".BSB......BSB...",
        ".BHHBBBBBBHHB...",
        ".BYKBBBBBBKYB...",
        ".WBBBBPPBBBBW...",
        "..WWWWWWWWWW....",
        ".WWBBWWWWBBWW...",
        ".WWBBBBBBBBWW...",
        "..SSBBBBBBSS....",
        "...SSBBBBSS.....",
        "..WW......WW....",
        "..WW......WW....",
        "................",
        "................"};

    const Sprite Climb1 = {
        ".B..........B...",
        ".BPB......BPB...",
        ".BSB......BSB...",
        ".BHHBBBBBBHHB...",
        ".BYKBBBBBBKYB...",
        ".WBBBBPPBBBBW...",
        "..WWWWWWWWWW....",
        ".WWBBWWWWBB.....",
        ".WWBBBBBBBBS....",
        "..SBBBBBBBBWW...",
        "..SSBBBBBBBWW...",
        "...SSBBBBSS..S..",
        "...WW....WW..SS.",
        "..............S.",
        "................",
        "................"};

    const Sprite Climb2 = {
        ".B..........B...",
        ".BPB......BPB...",
        ".BSB......BSB...",
        ".BHHBBBBBBHHB...",
        ".BYKBBBBBBKYB...",
        ".WBBBBPPBBBBW...",
        "..WWWWWWWWWW....",
        "...BBWWWWBBWW...",
        "..SBBBBBBBBWW...",
        ".WWBBBBBBBBS....",
        ".WWBBBBBBBBSS...",
        "...SSBBBBSS.S...",
        "....WW..WW..SS..",
        ".............S..",
        "................",
        "................"};

    const Sprite Grabbed = {
        "...B......B.....",
        "..BPB....BPB....",
        "..BSB....BSB....",
        ".BHHBBBBBBHHB...",
        ".BBBBBBBBBBBB...",
        ".BYKBBBBBBKYB...",
        ".WBBBBPPBBBBW...",
        "..WWWWWWWWWW....",
        "...BBWWWWBB.....",
        "..SBBWWWWBBS....",
        "..SSBBBBBBSS....",
        "...SSBBBBSS.S...",
        "....WW..WW..SS..",
        "....WW..WW...S..",
        "................",
        "................"};

    const Sprite Sleep = {
        "................",
        "................",
        "................",
        "................",
        "................",
        "................",
        "................",
        "..B......B......",
        ".BPB....BPB.....",
        ".BHHBBBBBBBS....",
        "BBBBBBBBBBBBSS..",
        "BKKBBBPPBBBBBS..",
        "BBBBBBBBWWBBBS..",
        ".SBBBBBBWWBBSS..",
        "..SSBBBBBBBBSS..",
        "...WWWWWWWWWW..."};
}
