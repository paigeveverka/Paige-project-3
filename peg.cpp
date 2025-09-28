// Copyright (c) 2024 Nathan Greenfield. All rights reserved
#include "peg.h"

// Default Constructor
Peg::Peg()
{
    // Member Variables
    xCoordinate = 50;
    yCoordinate = 50;
    height = 150;
    width = 50;
    pegColor = "BLACK";
}

Peg::Peg(int inx, int iny, int inwidth, int inheight)
{
    // Parametrized constructor
    xCoordinate = inx;
    yCoordinate = iny;
    width = inwidth;
    height = inheight;
    // Makes sure pegs are always black
    pegColor = "BLACK";
}

void Peg::draw(GWindow &window)
{
    double xCoordTop = xCoordinate - (width / 2.0);
    double yCoordTop = (yCoordinate - height);

    window.setColor(pegColor);
    window.fillRect(xCoordTop, yCoordTop, width, height);

    // For loop to draw each disk on the pegs.
    for (Disk &disk : disks)
    {
        disk.draw(window);
    }
}

void Peg::addDisk(Disk Disk)
{
    // Find the amount of disks on the peg by using size() because it is stored in a vector
    int diskAmount = disks.size();
    int diskX = xCoordinate;
    int diskY = yCoordinate - (Disk.getHeight() * (diskAmount));

    Disk.setX(diskX);
    Disk.setY(diskY);

    // Adds disk to vector
    disks.push_back(Disk);
}

Disk Peg::removeDisk()
{
    // Get last disk in the vector
    Disk tempDisk = disks[disks.size() - 1];
    // Remove the disk from the vector
    disks.pop_back();
    // Return the removed disk
    return tempDisk;
}