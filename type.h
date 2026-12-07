#ifndef TYPE_H
#define TYPE_H

#include <vector>

typedef std::vector<char> ligne;
typedef std::vector<ligne> matrice2D;

// Structure Position
struct position {
    unsigned abscisse;
    unsigned ordonnee;
};

#endif // TYPE_H
