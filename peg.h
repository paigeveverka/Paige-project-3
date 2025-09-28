// Copyright (c) 2024 Nathan Greenfield. All rights reserved
#pragma once

#include "disk.h"
#include <string>
#include <vector>

class Peg
{
public:
    // Default constructor
    Peg();

    // Parametric Contructor
    Peg(int inx, int iny, int inwidth, int inheight);

    void draw(GWindow &window);

    // Adds top disk without modifying the disk
    void addDisk(Disk Disk);

    Disk removeDisk();

private:
    // Vector to hold the disks on the pegs
    std::vector<Disk> disks;

    // Member Vars
    int xCoordinate;
    int yCoordinate;
    int height;
    int width;
    std::string pegColor;
};
