#include "menus.h"
#include "affichage.h"
#include "affichage_ftxui.h"
#include "constantes.h"
#include "coop.h"
#include "jeu.h"
#include "modes.h"

#include <cctype>
#include <string>
#include <vector>

using namespace std;

/**
 * @brief Affiche la ligne de bordure du cadre des menus
 */
static void afficherBordMenu() {
    couleur(kMagenta);
    cout << "+";
    for (unsigned i = 0; i < kLargeurMenu + 2; ++i) cout << "=";
    cout << "+" << endl;
    couleur(kReset);
}

/**
 * @brief Affiche un cadre de menu avec le choix selectionne en cyan
 * @param titre Titre centre en haut du cadre
 * @param items Liste des choix proposes
 * @param selection Index du choix surligne
 */
void afficherCadre(const string & titre,
                   const vector<string> & items,
                   unsigned selection) {
    if (gModeAffichage == 1) {
        menuFtxui(titre, items, selection);
        return;
    }
    afficherBordMenu();

    // Titre centre
    size_t marge = (kLargeurMenu > titre.size())
                   ? (kLargeurMenu - titre.size()) / 2 : 0;
    couleur(kMagenta); cout << "||"; couleur(kReset);
    cout << string(marge, ' ') << titre
         << string(kLargeurMenu - marge - titre.size(), ' ');
    couleur(kMagenta); cout << "||" << endl; couleur(kReset);

    // Ligne vide pour aerer
    couleur(kMagenta); cout << "||"; couleur(kReset);
    cout << string(kLargeurMenu, ' ');
    couleur(kMagenta); cout << "||" << endl; couleur(kReset);

    for (unsigned i = 0; i < items.size(); ++i) {
        couleur(kMagenta); cout << "||"; couleur(kReset);
        cout << "  ";
        if (i == selection) couleur(kCyan);
        cout << (i == selection ? "> " : "  ")
             << (i + 1) << ". " << items[i];
        if (i == selection) couleur(kReset);
        size_t utilise = 7 + items[i].size();
        if (utilise < kLargeurMenu)
            cout << string(kLargeurMenu - utilise, ' ');
        couleur(kMagenta); cout << "||" << endl; couleur(kReset);
    }

    // Ligne vide, pied de page et bordure basse
    couleur(kMagenta); cout << "||"; couleur(kReset);
    cout << string(kLargeurMenu, ' ');
    couleur(kMagenta); cout << "||" << endl; couleur(kReset);
    afficherBordMenu();

    string aide = "  z/s : naviguer | Entree : valider | 1-"
                  + to_string(items.size()) + " : acces direct";
    couleur(kMagenta); cout << "||"; couleur(kReset);
    cout << aide
         << string(kLargeurMenu > aide.size() ? kLargeurMenu - aide.size() : 0, ' ');
    couleur(kMagenta); cout << "||" << endl; couleur(kReset);
    afficherBordMenu();
}

/**
 * @brief Boucle de navigation commune aux deux menus
 * @param titre Titre du cadre
 * @param items Liste des choix
 * @return Numero du choix (1 a items.size()), 0 si Echap ou Ctrl+D
 */
static int menuInteractif(const string & titre,
                          const vector<string> & items) {
    if (gModeAffichage == 1) return menuFtxui(titre, items);

    unsigned selection = 0;
    while (true) {
        clearScreen(); // Pour fixe le problème d'affichage, voir issu 26
        afficherBanner(); // On remet la banniere
        afficherCadre(titre, items, selection);
        char touche = static_cast<char>(
            tolower(static_cast<unsigned char>(getch())));

        if (touche == kToucheFinFlux) return 0;    // fin de flux (Ctrl+D)
        if (kSaisieAutorisee.find(touche) == std::string::npos)
            continue;                               // saisie non autorisee
        if (touche == kToucheMenuCtrlD) return 0;  // Ctrl+D en mode brut
        if (touche == kToucheMenuEchap) return 0;  // Echap
        if (touche == '\n' || touche == '\r')
            return static_cast<int>(selection + 1);
        if (touche == kToucheMenuHaut)
            selection = (selection + items.size() - 1) % items.size();
        else if (touche == kToucheMenuBas)
            selection = (selection + 1) % items.size();
        else if (touche >= kTouchePremierChoix &&
                 touche < static_cast<char>(kTouchePremierChoix + items.size())) {
            viderEntree();
            return touche - '0';
        }
    }
}

/**
 * @brief Affiche le menu principal et renvoie le choix (0 = quitter)
 */
int afficherMenuPrincipal() {
    vector<string> items = {"Jouer", "Afficher les règles",
                            "Afficher le Top 10", "Quitter"};
    clearScreen();
    afficherBanner();
    return menuInteractif("MENU PRINCIPAL", items);
}

/**
 * @brief Affiche le sous-menu "Jouer" et renvoie le choix (0 = retour)
 */
int afficherMenuJouer() {
    vector<string> items = {"Campagne", "Mode Aléatoire",
                            "Charger un fichier",
                            "Coop 2 joueurs (pierres magiques)",
                            "Mode Infernale",
                            "Menu principal"};
    clearScreen();
    afficherBanner();
    int choix = menuInteractif("MENU JOUER", items);
    if (choix == 0) return 6;   // Echap ou Ctrl+D : retour au menu principal

    switch (choix) {
    case 1:
        lancerPartieCampagne();
        break;
    case 2:
        lancerPartie();
        break;
    case 3: {
        viderEntree();          // l'Entree eventuelle apres le chiffre
        string nomFichier;
        lireLigne("Nom du fichier (ex: niveau1.yaml) : ", nomFichier);
        lancerPartieFichier(nomFichier);
        break;
    }
    case 4:
        lancerPartieCoop();
        break;
    case 5:
        lancerPartieInfernale();
        break;
    case 6:
        break;
    default:
        break;
    }
    return choix;
}
