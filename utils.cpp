#include "utils.hpp"

// Définition de la constante globale
const double PI = 3.141592653589793238463;

int get_magnet_coord(double grid_side, double t)
{
    return t / grid_side + (t >= 0 ? 0.5 : -0.5);
}
