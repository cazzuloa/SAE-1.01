#include "chemin.h"
#include "constantes.h"

#include <queue>

using namespace std;

int distanceMinimale(const matrice2D & mat, const position & posJoueur,
                    const position & posArrivee, const parametres & params) {

    int lignes = mat.size();
    int colonnes = mat[0].size();

    int dist[50][100];              // tableau fixe
    for (int i = 0; i < lignes; ++i)
        for (int j = 0; j < colonnes; ++j)
            dist[i][j] = -1;         // -1 = pas encore visite

    queue<position> file;

    int depL = posJoueur.ordonnee;
    int depC = posJoueur.abscisse;
    dist[depL][depC] = 0;
    file.push(posJoueur);

    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};

    while (!file.empty()) {
        position actuelle = file.front();
        file.pop();

        int o = actuelle.ordonnee;
        int a = actuelle.abscisse;
        int d = dist[o][a];

        for (int i = 0; i < 4; ++i) {
            int no = o + dx[i];      // -1 reste bien -1
            int na = a + dy[i];

            if (no < 0 || no >= lignes || na < 0 || na >= colonnes)
                continue;

            if (mat[no][na] == params.symboleMur) continue;
            if (dist[no][na] != -1) continue;

            if (no == (int)posArrivee.ordonnee &&
                na == (int)posArrivee.abscisse)
                return d + 1;

            dist[no][na] = d + 1;

            position suivante;
            suivante.ordonnee = no;
            suivante.abscisse = na;
            file.push(suivante);
        }
    }

    return -1;
}