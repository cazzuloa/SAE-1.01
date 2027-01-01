#include "affichage.h"
#include "constantes.h"
#include "jeu.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Mode d'affichage actif : 0 = Classique (ANSI), 1 = FTXUI
int gModeAffichage = 0;

/**
 * @brief Permet d'effacer l'écran
 */
void clearScreen () {
    cout << kVt100Clear;
}

/**
 * @brief Change la couleur du texte (codes VT100)
 * @param coul Code de couleur VT100 (voir constantes.h)
 * @note Prog10, ex 1
 */

void couleur (const unsigned & coul) {
    cout << kVt100Prefixe << coul << "m";
}

/**
 * @brief Affiche une matrice 2D dans le terminal
 *
 * Chaque case du labyrinthe est dessinee comme un petit carre de kTailleMur x kTailleMur caracteres.
 * Un mur ('#') remplit tout le carre, alors que le joueur, le drapeau et le vide
 * sont affichés une seule fois, au milieu du carre.
 *
 * La matrice de jeu ne change pas : elle garde 1 case = 1 caractere.
 * Seul l'affichage est different (c'est plus joli sans compliquer les deplacements).
 *
 * @note Prog10, ex2 / Prog13, ex3
 */

void afficheMatrice2D(const matrice2D & mat, const parametres & params,
                      const position & posJoueur, unsigned rayon) {
    if (gModeAffichage == 1) {
        afficherGrilleFtxui(mat, params, posJoueur, rayon);
        return;
    }

    // Nombre de lignes et de colonnes de la grille "logique" (une case = un char)
    unsigned nbLignes   = mat.size();
    unsigned nbColonnes = mat[0].size();

    unsigned tailleMur = params.tailleMur;
    if (tailleMur == 0) tailleMur = 1;

    // Le milieu du carre : avec 3x3 c'est la case numero 1 (entre 0 et 2)
    unsigned centre = tailleMur / 2;

    // --- 1) On dessine le bord du haut ---
    cout << "+";
    for (unsigned j = 0; j < (nbColonnes * tailleMur)+2; ++j) cout << "=";
    cout << "+" << endl;

    // --- 2) On parcourt chaque ligne du labyrinthe ---
    for (unsigned i = 0; i < nbLignes; ++i) {

        // Pour une seule ligne logique, on ecrit tailleMur lignes a l'ecran
        for (unsigned lig = 0; lig < tailleMur; ++lig) {

            cout << "||"; // bordure de gauche

            // On parcourt chaque colonne de la ligne
            for (unsigned j = 0; j < nbColonnes; ++j) {

                char c = mat[i][j]; // le caractere stocke dans la case

                // Brouillard : on masque les cases hors du rayon de vision
                if (rayon > 0) {
                    unsigned dist = (i > posJoueur.ordonnee
                                     ? i - posJoueur.ordonnee
                                     : posJoueur.ordonnee - i)
                                  + (j > posJoueur.abscisse
                                     ? j - posJoueur.abscisse
                                     : posJoueur.abscisse - j);
                    if (dist > rayon) c = ' ';
                }

                if (c == params.symboleMur) {
                    // C'est un mur : on colorie et on remplit TOUT le carre de '#'
                    couleur(params.couleurMur);
                    for (unsigned col = 0; col < tailleMur; col++) cout << kMur;
                    couleur(kReset);
                }
                else if (c == kPorte) {
                    // Porte fermee : on remplit tout le carre, comme un mur,
                    // avec le symbole D au centre pour montrer la serrure.
                    couleur(kCyan);
                    for (unsigned col = 0; col < tailleMur; col++) {
                        if (lig == centre && col == centre) cout << kPorte;
                        else cout << '|';
                    }
                    couleur(kReset);
                }
                else {
                    // Ce n'est pas un mur :
                    // on ne met le symbole (X, O ou vide)
                    // et des espaces tout autour pour garder la meme taille
                    for (unsigned col = 0; col < tailleMur; col++) {

                        if (lig == centre && col == centre) {
                            // On est au milieu du carre : on affiche le symbole
                            if (c == params.symboleJoueur) {
                                couleur(params.couleurJoueur); cout << c; couleur(kReset);
                            }
                            else if (c == params.symboleJoueur2) {
                                couleur(params.couleurJoueur2); cout << c; couleur(kReset);
                            }
                            else if (c == params.symboleDrapeau) {
                                couleur(params.couleurDrapeau); cout << c; couleur(kReset);
                            }
                            else if (c == kCle) {
                                couleur(kJaune); cout << c; couleur(kReset);
                            }
                            else if (c == kBonus) {
                                couleur(kJaune); cout << c; couleur(kReset);
                            }
                            else if (c == kTeleporteur) {
                                couleur(kCyan); cout << c; couleur(kReset);
                            }
                            else if (c == kPierre) {
                                // Pierre magique non occupee
                                couleur(kJaune); cout << c; couleur(kReset);
                            }
                            else if (c == kGarde) {
                                couleur(kRouge); cout << c; couleur(kReset);
                            }
                            else cout << c; // case vide (' ')
                        }
                        else cout << ' '; // le reste du carre reste vide
                    }
                }
            }
            cout << "||" << endl; // bordure de droite
        }
    }

    // On dessine le bord du bas
    cout << "+";
    for (unsigned j = 0; j < (nbColonnes * tailleMur)+2; ++j) cout << "=";
    cout << "+" << endl;
}

/**
 * @brief Affiche une chaîne de caractères dans une couleur donnée
 * @param coul Code de couleur VT100
 * @param str Texte à afficher
 */
void afficherTexteCouleur(const unsigned & coul, const string & str) {
    cout << kVt100Prefixe << coul << "m";
    cout << str << endl;
    // Pour reset la couleur
    cout << kVt100Reset;
}

/**
 * @brief Affiche le classement des meilleurs scores (voir affichage.h).
 */
void afficherTop10 (const vector<score> & listeScores) {
    cout << endl;
    afficherTexteCouleur(kJaune, "===== TOP 10 =====");

    if (listeScores.empty()) {
        cout << "Aucun score enregistre." << endl;
        return;
    }

    for (size_t i = 0; i < listeScores.size(); ++i) {
        if (i == 0) couleur(kJaune);  // 1er en jaune/or, c'est juste le goat
        else couleur(kReset);
        cout << setw(2) << (i + 1) << ". "
             << setw(12) << listeScores[i].pseudo
             << "  " << setw(5) << listeScores[i].points << " pts"
             << "  " << setw(4) << listeScores[i].nbCoups << " coups"
             << "  (opt " << setw(3) << listeScores[i].nbOptimaux << ")"
             << "  " << listeScores[i].niveau << endl;
    }
    couleur(kReset);
}

/**
 * @brief Affiche le HUD : nombre de coups, vies restantes et cle
 */
void afficherHUD(unsigned nbCoups, unsigned nbVies, bool aLaCle, bool estNuit) {
    cout << "Coups : " << nbCoups << " | "
         << (estNuit ? "Nuit (R=" : "Jour (R=")
         << (estNuit ? kNuitRayon : kJourRayon) << ")"
         << " | Vies : ";
    for (unsigned i = 0; i < kViesInitiales; ++i) {
        if (i < nbVies) {
            couleur(kRouge);
            cout << "❤️";
        }
        else {
            couleur(kNoir);
            cout << "🖤";
        }
        couleur(kReset);
    }
    cout << " | Cle : " << (aLaCle ? "oui" : "non") << endl;
}

/**
 * @brief Affiche le HUD du mode coop : coups, vies partagees et portes
 */
void afficherHUDCoop(unsigned nbCoups, unsigned nbVies,
                     bool portesOuvertes) {
    cout << "Coups : " << nbCoups << " | Vies equipe : ";
    for (unsigned i = 0; i < kViesCoop; ++i) {
        if (i < nbVies) {
            couleur(kRouge);
            cout << "❤️";
        }
        else {
            couleur(kNoir);
            cout << "🖤";
        }
        couleur(kReset);
    }
    cout << " | Portes : ";
    if (portesOuvertes) couleur(kVert);
    else                couleur(kRouge);
    cout << (portesOuvertes ? "OUVERTES" : "FERMEES");
    couleur(kReset);
    cout << endl;
}

/**
 * @brief Affiche une pause simple : une touche pour continuer
 */
void attendreEntree() {
    cout << endl << "Appuyez sur une touche pour continuer...";
    getch();
    cout << endl;
}

/**
 * @brief Affiche les regles du jeu depuis le menu principal
 */
void afficherRegles() {
    ifstream fichier(cheminTexte("regle.txt"));
    clearScreen();

    if (!fichier) {
        cout << "Impossible d'ouvrir regle.txt." << endl;
        attendreEntree();
        return;
    }

    cout << endl;
    afficherTexteCouleur(kJaune, "===== REGLES DU JEU =====");

    string ligne;
    while (getline(fichier, ligne)) {
        cout << ligne << endl;
    }

    attendreEntree();
}
/**
 * @brief afficherBanner
 */
void afficherBanner() {
    ifstream fichier(cheminTexte("banner.txt"));

    string ligne;
    while (getline(fichier, ligne)) {
        cout << ligne << endl;
    }

    cout << endl;
}

/**
 * @brief Affiche un texte de lore, une pause toutes les 3 phrases.
 */
void afficherLore(const string & nomFichier) {
    ifstream flux(cheminTexte(nomFichier));
    if (!flux.is_open()) return;   // fichier absent, on joue quand meme

    clearScreen();
    cout << endl;

    unsigned compteur = 0;
    string ligne;

    while (getline(flux, ligne)) {
        if (ligne.empty()) continue;

        cout << ligne << endl;
        ++compteur;

        if (compteur % kLignesParPauseLore == 0) {
            cout << endl << "Entrée pour continuer..." << endl;
            string reponse;
            getline(cin, reponse);
        }
    }

    if (compteur % kLignesParPauseLore != 0) {
        cout << endl << "Entrée pour continuer..." << endl;
        string reponse;
        getline(cin, reponse);
    }
}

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
        cout << "Nom du fichier (ex: niveau1.yaml) : ";
        string nomFichier;
        getline(cin, nomFichier);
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
