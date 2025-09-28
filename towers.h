// Copyright (c) 2024 Nathan Greenfield. All rights reserved
#pragma once

#include <iostream>
#include <vector>
#include <string>
#include "disk.h"
#include "peg.h"

const int minPeg = 1;
const int maxPeg = 3;
const int maxWindowHeight = 1000;
const int minWindowHeight = 200;
const int maxWindowWidth = 1000;
const int minWindowWidth = 200;

class Towers
{
public:
    // Default Constructor for the tower class
    Towers();
    // Prompts user for amount of disks
    int promptForDisks();
    // Prompts user for start pegs and end pegs
    void promptForPegs(int &startPeg, int &endPeg);
    // Prompts user for pause time
    int promptForPause();
    // Prompts user for window dimensions
    void promptForWindowSize(int &width, int &height);
    // Draws
    void draw(GWindow &window, std::vector<Peg> &pegs, int &pauseTime);
    // Move disk removes the start disk and adds the end disk
    void moveDisk(GWindow &window, std::vector<Peg> &pegs, int startPeg, int endPeg, int pauseTime);
    // Solves tower of hanoi function with recursion. Function calls itself and uses temp peg.
    void towerSolver(GWindow &window, std::vector<Peg> &pegs, int startPeg, int endPeg, int pauseTime, int numDisksToMove);
    // Tower run runs the program
    void towerRun();

private:
};