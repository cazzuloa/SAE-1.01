#include "affichage.h"
#include "constantes.h"
#include "jeu.h"
#include "scores.h"

#include <cstdlib>
#include <ctime>

using namespace std;

/**
 * @brief Affiche le menu principal et lance l'action choisie.
 */
void ppal() {
    // Boucle principale du jeu
    while (true) {
        int choix = afficherMenuPrincipal();

        // Source - https://stackoverflow.com/a/48594189
        // Posted by Snohdo
        // Retrieved 2026-12-16, License - CC BY-SA 3.0
        // Y avait une erreur de boucle infini quand on faisait ctrl + D
        // Ceci est fix (ici : choix == 0)
        if (choix == 0 || choix == kChoixQuitter) return;

        switch (choix) {
            case 1:
                afficherMenuJouer();
                break;
            case 2:
                afficherRegles();
                break;
            case 3:
                // Le classement est charge depuis scores.yaml
                afficherTop10(chargerScores(kFichierScores));
                attendreEntree();
                break;
            default:
                break;
        }
    }
}

/**
 * @brief Point d'entrée du programme : lance le menu principal
 * @return 0 si le programme s'est terminé normalement
 */
int main() {
    srand(time(nullptr));    // une seule fois pour tous les labyrinthes
    ppal();
    return 0;
}
