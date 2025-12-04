#include <stdio.h>
#include <string.h>

void calculateFuel(int fuelStock, int usedFuel, int refuelVal, int solarAdd, int currentPlanet, int targetPlanet) {
    if(currentPlanet > targetPlanet || fuelStock <= 0) {
        if(fuelStock <= 0)
            printf("Spacecraft cannot finish the journey.\n");
        else
            printf("Journey completed. Fuel Remaining: %d\n", fuelStock);
        return;
    }
    fuelStock = fuelStock - usedFuel;
    if(currentPlanet % 2 == 0) fuelStock = fuelStock + refuelVal;
    if(currentPlanet % 4 == 0) fuelStock = fuelStock + solarAdd;
    printf("Planet %d: Fuel Remaining = %d\n", currentPlanet, fuelStock);
    calculateFuel(fuelStock, usedFuel, refuelVal, solarAdd, currentPlanet+1, targetPlanet);
}

int main() {
    int fuelStock = 600;
    int usedFuel = 95;
    int refuelVal = 35;
    int solarAdd = 55;
    int currentPlanet = 1;
    int targetPlanet = 5;
    printf("Space Fuel Recursion Tracker\n");
    calculateFuel(fuelStock, usedFuel, refuelVal, solarAdd, currentPlanet, targetPlanet);
    return 0;
}
