// Copyright (c) 2024 Nathan Greenfield. All rights reserved
#include "towers.h"

Towers::Towers()
{
}

int Towers::promptForDisks()
{
    int numDisks = 0;

    // Check to see if the number of disks entered is between 10 and 2
    while (numDisks >= 10 || numDisks <= 2)
    {
        int numDisks = 0;
        while (true)
        {
            std::cout << "Please enter the number of disks: ";
            std::cin >> numDisks;
            if (numDisks > 2 && numDisks < 11)
            {
                break;
            }
            else
            {
                std::cout << "Invalid input! Please enter a number in the range ." << std::endl;
            }
        }
        return numDisks;
    }

    if (numDisks < 11 && numDisks > 2)
    {
        std::cout << "Please enter a number between 2 and 10! ";
    }

    return numDisks;
}

// gets pegs and gets user to input start and end pegs
void Towers::promptForPegs(int &startPeg, int &endPeg)
{
    while (true)
    {
        std::cout << "Enter the starting peg's position ";
        std::cin >> startPeg;

        std::cout << "Enter the ending peg's position ";
        std::cin >> endPeg;

        // if statement to make sure it is within the parameters
        if ((startPeg >= minPeg && startPeg <= maxPeg && endPeg >= minPeg && endPeg <= maxPeg && startPeg != endPeg))
        {
            break;
        }
        else
        {
            std::cout << "Please enter a number between 1 and 3 ";
        }
    }
}
// Gets user to enter pause time
int Towers::promptForPause()
{
    int pauseTime = 0;
    while (true)
    {
        std::cout << "Enter your desired pause time (between 1 and 1000000): ";
        std::cin >> pauseTime;
        if (pauseTime >= 1 && pauseTime <= 1000000)
        {
            break;
        }
        else
        {
            std::cout << "Please enter a pause time within the range." << std::endl;
        }
    }
    return pauseTime;
}
// gets window size and makes sure it is within the bounds
void Towers::promptForWindowSize(int &width, int &height)
{

    while (true)
    {
        std::cout << "Enter window width ";
        std::cin >> width;

        std::cout << "Enter window height ";
        std::cin >> height;

        if (height >= minWindowHeight && height <= maxWindowHeight && width >= minWindowWidth && width <= maxWindowWidth)
        {
            break;
        }
        else
        {
            std::cout << "Please enter dimensions within the range ";
        }
    }
}

// Draws each peg
void Towers::draw(GWindow &window, std::vector<Peg> &pegs, int &pauseTime)
{
    window.clear();

    // Range based for loop to draw each peg
    for (Peg &Peg : pegs)
    {
        Peg.draw(window);
    }

    pause(pauseTime);
}

void Towers::towerSolver(GWindow &window, std::vector<Peg> &pegs, int startPeg, int endPeg, int pauseTime, int numDisksToMove)
{
    // Base case is when there is only one to move.
    if (numDisksToMove == 1)
    {
        moveDisk(window, pegs, startPeg, endPeg, pauseTime);
    }
    else
    {
        // Define the temp peg as other peg than the start and end
        int tempPeg = (3 - (endPeg + startPeg));

        // Use recursion and temp peg and move n-1 disks
        towerSolver(window, pegs, startPeg, tempPeg, pauseTime, numDisksToMove - 1);
        // Call move disk function with start and end pegs
        moveDisk(window, pegs, startPeg, endPeg, pauseTime);
        // Use recursion again and end with the temp pegs and end pegs. Continues until solved.
        towerSolver(window, pegs, tempPeg, endPeg, pauseTime, numDisksToMove - 1);
    }
}

void Towers::moveDisk(GWindow &window, std::vector<Peg> &pegs, int startPeg, int endPeg, int pauseTime)
{
    // Finds start peg and removes disk from it
    Disk disk = pegs[startPeg].removeDisk();

    // Finds end peg and adds the disk that was removed
    pegs[endPeg].addDisk(disk);

    draw(window, pegs, pauseTime);
}

void Towers::towerRun()
{
    int numDisk = promptForDisks();
    int startPeg, endPeg;
    promptForPegs(startPeg, endPeg);
    int pauseTime = promptForPause();
    int width, height;
    promptForWindowSize(width, height);

    // Default Constructor
    Towers tower = Towers();

    // Make a window
    GWindow window(width, height);

    // Vector of colors so that the disks are different colors.
    std::vector<std::string> colors = {"RED", "PINK", "VIOLET", "CYAN", "GREY",
                                       "PURPLE",
                                       "BLACK", "RED", "MAGENTA", "PINK"};

    std::vector<Peg> pegs(3);

    const double pegHeight = 150;
    const double pegWidth = 10;
    const double pegSeperation = width * 0.25;
    const double pegYPosition = height - pegHeight - 25;

    // For loop to find the peg position in each window
    for (int i = 0; i < 3; i++)
    {
        double xPosition = pegSeperation * (i + 1);
        pegs[i] = Peg(xPosition, pegYPosition, pegWidth, pegHeight);
    }

    const int maxDiskWidth = 100;
    const int minDiskWidth = 20;
    const int maxDiskHeight = 20;

    // Loop through the number of disks
    for (int i = 0; i < numDisk; i++)
    {
        int diskWidth = maxDiskWidth - i * 10;
        int diskHeight = maxDiskHeight;
        // has disks start widest at the bottom.
        Disk disk(0, 0, diskWidth, maxDiskHeight, colors[i]);

        pegs[startPeg - 1].addDisk(disk);
    }

    draw(window, pegs, pauseTime);

    // Call tower solver function
    towerSolver(window, pegs, startPeg - 1, endPeg - 1, pauseTime, numDisk);
}