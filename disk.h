// Copyright (c) 2024 Nathan Greenfield. All rights reserved
#pragma once

#include <iostream>
#include "gwindow.h"
#include <string>

class Disk
{

private:
    // member variables
    int xCoordinate;
    int yCoordinate;
    int height;
    int width;
    std::string diskColor;

public:
    // Default Constructor
    Disk();

    // Parametric Constructor
    Disk(int inx, int iny, int inwidth, int inheight, std::string inc);

    // setters
    void setX(int x);
    void setY(int y);
    void setW(int W);
    void setH(int H);

    // getters

    int getHeight();
    int getWidth();
    int getX();
    int getY();

    void draw(GWindow &window);
};