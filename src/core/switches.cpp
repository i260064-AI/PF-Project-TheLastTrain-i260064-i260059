#include "switches.h"
#include "state.h"
#include "util.h"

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
                                if (objectives[OBJ_FUSE_INSTALLED])
                                {
                                    return false; // Fuse already installed
                                }

                                int fuseIndex = -1;

                                for (int i = 0; i < inventoryCount && i < MAX_INVENTORY_CAPACITY; i++)
                                {
                                    if (inventory[i] == ENT_FUSE)
                                    {
                                        fuseIndex = i;
                                        break;
                                    }
                                }

                                if (fuseIndex == -1)
                                {
                                    return false; // Fuse not found in inventory
                                }

                                for (int j = fuseIndex; j < inventoryCount - 1; j++)
                                {
                                    inventory[j] = inventory[j + 1];
                                }

                                inventory[inventoryCount - 1] = ENT_NONE;
                                inventoryCount--;

                                objectives[OBJ_FUSE_INSTALLED] = true;

                                if (objectives[OBJ_LIFT_PASS])
                                {
                                    objectives[OBJ_LIFT2_ACTIVE] = true;
                                }
                                
                                score = score + SCORE_INSTALL_FUSE;
                                return true;
                             }

bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES])
                      {
                        if (enteredCode == nullptr)
                        {
                            return false;
                        }

                        if (objectives[OBJ_CABINET_UNLOCKED])
                        {
                            return false;
                        }

                        if (!objectives[OBJ_CLUE_4] || !objectives[OBJ_CLUE_2] || !objectives[OBJ_CLUE_7])
                        {
                            return false;
                        }

                        return stringEquals(enteredCode, "427");
                      }