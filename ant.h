#pragma once

struct position
{
    int x;
    int y;
    bool iswhite = true;
};

position ant(int steps);
