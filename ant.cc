#include "ant.h"
#include <iostream>
#include <vector>
#include <utility>

int angle;

static std::vector<std::pair<int, int>> black;

position pos = {0,0};

void move(int angle)
{
    if(angle == 0)
    {
        pos.x++;
    }
    else if(angle == 90)
    {
        pos.y++;
    }
    else if(angle == 180)
    {
        pos.x--;
    }
    else if(angle == 270)
    {
        pos.y--;
    }
    return;
}

//흰색 칸에 있을 때: 칸을 검은색으로 바꾸고 → 시계 방향(오른쪽)으로 90도 회전 → 한 칸 전진
//검은색 칸에 있을 때: 칸을 흰색으로 바꾸고 → 반시계 방향(왼쪽)으로 90도 회전 → 한 칸 전진

position ant(int steps)
{
    if(steps == 0) angle = 90;
    //std::cout << pos.x << " , " << pos.y << "\n";
        bool iswhite = true;
        //std::cout << j << " : " << pos.x << " , " << pos.y << "\n";
        for(std::size_t i = 0; i<black.size(); i++)
        {
            if(black[i].first == pos.x && black[i].second == pos.y)
            {
                black.erase(black.begin() + i);
                iswhite = false; //검은색 칸에 있음
                break;
            }
        }
        if(iswhite)
        {
            black.push_back({pos.x, pos.y});
            angle = (angle+270)%360; //시계
            move(angle);
        }
        else if(!iswhite)
        {
            angle = (angle+90)%360; //반시계
            move(angle);
        }
    return {pos.x, pos.y, iswhite};
}