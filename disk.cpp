// Copyright (c) 2024 Nathan Greenfield. All rights reserved
#include "disk.h"

Disk::Disk()
{
    // initialize member variables
    xCoordinate = 0;
    yCoordinate = 0;
    height = 0;
    width = 0;
    diskColor = "";
}

Disk::Disk(int inx, int iny, int inwidth, int inheight, std::string inc)
{
    // initialize parametric function
    xCoordinate = inx;
    yCoordinate = iny;
    height = inheight;
    width = inwidth;
    diskColor = inc;
}
// Getters
int Disk::getHeight()
{
    return height;
}

int Disk::getWidth()
{
    return width;
}

int Disk::getX()
{
    return xCoordinate;
}

int Disk::getY()
{
    return yCoordinate;
}

// setters
void Disk::setX(int x)
{
    xCoordinate = x;
}

void Disk::setY(int y)
{
    yCoordinate = y;
}

void Disk::setW(int W)
{
    width = W;
}

void Disk::setH(int H)
{
    height = H;
}

void Disk::draw(GWindow &window)
{
    // Origin is the center of the box so we divide the with by half then go the full height up.

    double xCoordTop = xCoordinate - (width * 0.5);
    double yCoordTop = (yCoordinate - height);

    window.setColor(diskColor);
    window.fillRect(xCoordTop, yCoordTop, width, height);
}
