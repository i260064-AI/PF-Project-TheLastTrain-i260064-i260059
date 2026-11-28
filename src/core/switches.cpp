#include "switches.h"
#include "state.h"

// Door lock mechanics, lifts, and cabinet verification without structures

bool canUseLift1(int fromFloor, int toFloor)
{
    if (fromFloor == 1 && toFloor == 2)
    {
        return true;
    }
    else if (fromFloor == 2 && toFloor == 1)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft)
{
    if (fromFloor != 2 && fromFloor != 4 && fromFloor != 5)
    {
        return false;
    }
    if (toFloor != 2 && toFloor != 4 && toFloor != 5)
    {
        return false;
    }
    if (fromFloor == toFloor)
    {
        return false;
    }
    if (!lift2Operational && emergencyTripsLeft <= 0)
    {
        return false;
    }
    return true;
}

bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount)
{
    for (int i = 0; i < inventoryCount && i < MAX_INVENTORY_CAPACITY; i++)
    {
        if (inventory[i] == ENT_MASTER_KEY)
        {
            return true;
        }
    }
    return false;
}

bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                             bool objectives[NUM_OBJECTIVES], int& score)
                             {
                                
                             }



