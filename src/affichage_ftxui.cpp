#include "affichage.h"
#include "constantes.h"

#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/screen.hpp"

#include <string>
#include <utility>
#include <vector>

using namespace ftxui;

/**
 * @brief Convertit un code de couleur VT100 (constantes.h) en couleur FTXUI
 */
static Color couleurFtxui(unsigned code) {
    switch (code) {
        case kRouge:   return Color::Red;
        case kVert:    return Color::Green;
        case kJaune:   return Color::Yellow;
        case kBleu:    return Color::Blue;
        case kMagenta: return Color::Magenta;
        case kCyan:    return Color::Cyan;
        default:       return Color::Default;
    }
}

/**
 * @brief Affiche la grille de jeu avec FTXUI (voir affichage.h)
 *
 * La grille logique ne change pas : une case = un caractere.
 * Le rendu FTXUI remplace simplement les sequences VT100 de afficheMatrice2D.
 */
void afficherGrilleFtxui(const matrice2D & mat, const parametres & params,
                         const position & posJoueur, unsigned rayon) {
    if (mat.empty()) return;

    std::vector<Element> lignes;
    for (unsigned i = 0; i < mat.size(); ++i) {
        std::vector<Element> cases;
        for (unsigned j = 0; j < mat[i].size(); ++j) {
            char c = mat[i][j];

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

            Element element = text(std::string(1, c));
            if (c == params.symboleMur) {
                element = element | color(couleurFtxui(params.couleurMur));
            }
            else if (c == params.symboleJoueur) {
                element = element | color(couleurFtxui(params.couleurJoueur));
            }
            else if (c == params.symboleJoueur2) {
                element = element | color(couleurFtxui(params.couleurJoueur2));
            }
            else if (c == params.symboleDrapeau) {
                element = element | color(couleurFtxui(params.couleurDrapeau));
            }
            else if (c == kCle || c == kBonus || c == kPierre) {
                element = element | color(Color::Yellow);
            }
            else if (c == kPorte || c == kTeleporteur) {
                element = element | color(Color::Cyan);
            }
            else if (c == kGarde) {
                element = element | color(Color::Red);
            }
            cases.push_back(element);
        }
        lignes.push_back(hbox(std::move(cases)));
    }

    Element grille = vbox(std::move(lignes)) | border;

    // On limite l'ecran FTXUI a la taille de la grille (et du terminal)
    Dimensions dims = Dimension::Fit(grille);
    Dimensions term = Terminal::Size();
    if (dims.dimx > term.dimx) dims.dimx = term.dimx;
    if (dims.dimy > term.dimy - 2) dims.dimy = term.dimy - 2;

    auto screen = Screen::Create(Dimension::Fixed(dims.dimx),
                                 Dimension::Fixed(dims.dimy));
    Render(screen, grille);
    screen.Print();
}
