#include "chemin.h"
#include "constantes.h"

#include <vector>

using namespace std;

int distanceMinimale(const matrice2D & mat, const position & posJoueur,
                    const position & posArrivee, const parametres & params) {
    if (mat.empty() || mat[0].empty()) return -1;

    int lignes = mat.size();
    int colonnes = mat[0].size();
    int arriveeO = posArrivee.ordonnee;
    int arriveeA = posArrivee.abscisse;

    // dist[i][j] = nombre de pas pour aller de posJoueur a la case (i, j).
    // -1 veut dire : pas encore visitee.
    vector<vector<int>> dist(lignes, vector<int>(colonnes, -1));

    // La file des cases a traiter : on ajoute a la fin, on lit au debut.
    // On garde tout dans un vecteur et un index.
    vector<position> file;
    file.push_back(posJoueur);

    size_t i = 0;   // indice de la prochaine case a traiter dans "file"

    int joueurO = posJoueur.ordonnee;
    int joueurA = posJoueur.abscisse;
    if (joueurO >= lignes || joueurA >= colonnes)
        return -1;

    // Deja sur la case visee : aucun deplacement necessaire
    if (posJoueur.abscisse == posArrivee.abscisse &&
        posJoueur.ordonnee == posArrivee.ordonnee)
        return 0;

    dist[posJoueur.ordonnee][posJoueur.abscisse] = 0;

    while (i < file.size()) {
        position actuelle = file[i];
        ++i;

        int o = actuelle.ordonnee;
        int a = actuelle.abscisse;
        int d = dist[o][a];

        for (unsigned k = 0; k < kNbDirections; ++k) {
            int no = o + kDirOrd[k];
            int na = a + kDirAbs[k];

            // On reste dans les limites de la grille
            if (no < 0 || no >= lignes || na < 0 || na >= colonnes)
                continue;

            // Un mur, ou une case deja visitee : on ignore
            if (mat[no][na] == params.symboleMur) continue;
            if (dist[no][na] != -1) continue;

            // Premiere fois qu'on atteint l'arrivee ?
            // Comme on avance par couches, c'est forcement le plus court chemin.
            if (no == arriveeO && na == arriveeA) {
                return d + 1;
            }

            dist[no][na] = d + 1;
            position suivante;
            suivante.ordonnee = no;
            suivante.abscisse = na;
            file.push_back(suivante);
        }
    }

    // Aucun chemin trouvé
    return -1;
}