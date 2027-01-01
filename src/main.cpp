#include "affichage.h"
#include "constantes.h"
#include "jeu.h"
#include "scores.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/dom/elements.hpp"

#include <cstdlib>
#include <ctime>
#include <string>
#include <unistd.h>
#include <vector>

using namespace std;

/**
 * @brief Choix du mode d'affichage au demarrage
 * @return 0 pour Classique (ANSI), 1 pour FTXUI
 */
static int choisirModeAffichage(int argc, char * argv[]) {
    // Pas de terminal attache (ex. ./CTF </dev/null) : pas de menu bloquant
    if (!isatty(STDIN_FILENO)) return 0;

    if (argc > 1) {
        string arg = argv[1];
        if (arg == "--classique") return 0;
        if (arg == "--ftxui") return 1;
    }

    using namespace ftxui;
    vector<string> choix = {"Classique (ANSI)", "FTXUI"};
    int selection = 0;
    auto screen = ScreenInteractive::TerminalOutput();
    MenuOption option;
    option.on_enter = screen.ExitLoopClosure();
    auto menu = Menu(&choix, &selection, option);
    auto vue = Renderer(menu, [&] {
        return vbox({
            text("MODE D'AFFICHAGE"),
            separator(),
            menu->Render(),
            text("Fleches : naviguer | Entree : valider"),
        }) | border;
    });
    screen.Loop(vue);
    return selection;
}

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
 * @brief Point d'entrée du programme : choisit le mode puis lance le menu principal
 * @return 0 si le programme s'est terminé normalement
 */
int main(int argc, char * argv[]) {
    srand(time(nullptr));    // une seule fois pour tous les labyrinthes
    gModeAffichage = choisirModeAffichage(argc, argv);
    ppal();
    return 0;
}
