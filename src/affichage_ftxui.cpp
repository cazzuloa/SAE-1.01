#include "affichage.h"
#include "affichage_ftxui.h"
#include "constantes.h"

#include "ftxui/component/component.hpp"
#include "ftxui/component/screen_interactive.hpp"
#include "ftxui/dom/elements.hpp"
#include "ftxui/screen/screen.hpp"

#include <string>
#include <vector>

using namespace std;

/**
 * @brief Convertit un code de couleur VT100 (constantes.h) en couleur FTXUI
 */
static ftxui::Color couleurFtxui(unsigned code) {
    switch (code) {
        case kRouge:   return ftxui::Color::Red;
        case kVert:    return ftxui::Color::Green;
        case kJaune:   return ftxui::Color::Yellow;
        case kBleu:    return ftxui::Color::Blue;
        case kMagenta: return ftxui::Color::Magenta;
        case kCyan:    return ftxui::Color::Cyan;
        default:       return ftxui::Color::Default;
    }
}

/**
 * @brief Affiche un element FTXUI a la taille de l'element (et du terminal)
 */
void renderFtxui(ftxui::Element element) {
    ftxui::Dimensions dims = ftxui::Dimension::Fit(element);
    ftxui::Dimensions term = ftxui::Terminal::Size();
    if (dims.dimx > term.dimx) dims.dimx = term.dimx;
    if (dims.dimy > term.dimy - 2) dims.dimy = term.dimy - 2;

    auto screen = ftxui::Screen::Create(ftxui::Dimension::Fixed(dims.dimx),
                                        ftxui::Dimension::Fixed(dims.dimy));
    ftxui::Render(screen, element);
    screen.Print();
    cout << endl;   // Screen::Print() ne termine pas la ligne
}

/**
 * @brief Menu interactif FTXUI (voir affichage_ftxui.h)
 */
int menuFtxui(const string & titre, const vector<string> & items,
              unsigned selection) {
    if (items.empty()) return 0;

    int choix = static_cast<int>(selection);
    auto screen = ftxui::ScreenInteractive::TerminalOutput();
    auto quitter = screen.ExitLoopClosure();

    ftxui::MenuOption option;
    option.on_enter = quitter;
    auto menu = ftxui::Menu(&items, &choix, option);

    // Echap, Ctrl+D ou touche 1..9 : meme comportement que le menu classique
    auto events = ftxui::CatchEvent(menu, [&](ftxui::Event e) {
        if (e == ftxui::Event::Escape || e == ftxui::Event::CtrlD) {
            choix = -1;
            quitter();
            return true;
        }
        if (e.is_character() && e.character().size() == 1 &&
            e.character()[0] >= '1' &&
            e.character()[0] < static_cast<char>('1' + items.size())) {
            choix = e.character()[0] - '1';
            quitter();
            return true;
        }
        return false;
    });

    auto vue = ftxui::Renderer(events, [&] {
        vector<ftxui::Element> contenu;
        if (!titre.empty()) {
            contenu.push_back(ftxui::text(titre) | ftxui::bold
                              | ftxui::color(ftxui::Color::Yellow));
            contenu.push_back(ftxui::separator());
        }
        contenu.push_back(menu->Render());
        contenu.push_back(ftxui::text("Fleches : naviguer | Entree : valider | 1-"
                                      + to_string(items.size())
                                      + " : acces direct | Echap : retour"));
        return ftxui::vbox(contenu) | ftxui::border;
    });

    screen.Loop(vue);
    return (choix < 0) ? 0 : choix + 1;
}

/**
 * @brief Affiche un titre et des lignes de texte avec FTXUI
 */
void afficherTexteFtxui(const string & titre, const vector<string> & lignes,
                        bool cadre) {
    vector<ftxui::Element> contenu;
    if (!titre.empty()) {
        contenu.push_back(ftxui::text(titre) | ftxui::bold
                          | ftxui::color(ftxui::Color::Yellow));
        if (cadre) contenu.push_back(ftxui::separator());
    }
    for (const auto & lig : lignes) contenu.push_back(ftxui::text(lig));

    ftxui::Element vue = ftxui::vbox(contenu);
    if (cadre) vue = vue | ftxui::border;
    renderFtxui(vue);
}

/**
 * @brief Affiche la grille de jeu avec FTXUI (voir affichage.h)
 */
void afficherGrilleFtxui(const matrice2D & mat, const parametres & params,
                         const position & posJoueur, unsigned rayon) {
    if (mat.empty()) return;

    vector<ftxui::Element> lignes;
    for (unsigned i = 0; i < mat.size(); ++i) {
        vector<ftxui::Element> cases;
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

            ftxui::Element element = ftxui::text(string(1, c));
            if (c == params.symboleMur) {
                element = element | ftxui::color(couleurFtxui(params.couleurMur));
            }
            else if (c == params.symboleJoueur) {
                element = element | ftxui::color(couleurFtxui(params.couleurJoueur));
            }
            else if (c == params.symboleJoueur2) {
                element = element | ftxui::color(couleurFtxui(params.couleurJoueur2));
            }
            else if (c == params.symboleDrapeau) {
                element = element | ftxui::color(couleurFtxui(params.couleurDrapeau));
            }
            else if (c == kCle || c == kBonus || c == kPierre) {
                element = element | ftxui::color(ftxui::Color::Yellow);
            }
            else if (c == kPorte || c == kTeleporteur) {
                element = element | ftxui::color(ftxui::Color::Cyan);
            }
            else if (c == kGarde) {
                element = element | ftxui::color(ftxui::Color::Red);
            }
            cases.push_back(element);
        }
        lignes.push_back(ftxui::hbox(cases));
    }

    renderFtxui(ftxui::vbox(lignes) | ftxui::border);
}

/**
 * @brief Affiche le HUD solo avec FTXUI
 */
void afficherHudFtxui(unsigned nbCoups, unsigned nbVies, bool aLaCle,
                      bool estNuit) {
    cout << endl;
    string vies;
    for (unsigned i = 0; i < kViesInitiales; ++i)
        vies += (i < nbVies) ? "♥" : "♡";

    string jourNuit = estNuit
        ? "Nuit (R=" + to_string(kNuitRayon) + ")"
        : "Jour (R=" + to_string(kJourRayon) + ")";

    renderFtxui(ftxui::hbox({
        ftxui::text("Coups : " + to_string(nbCoups)),
        ftxui::text(" | " + jourNuit),
        ftxui::text(" | Vies : "),
        ftxui::text(vies) | ftxui::color(ftxui::Color::Red),
        ftxui::text(" | Cle : " + string(aLaCle ? "oui" : "non")),
    }));
}

/**
 * @brief Affiche le HUD du mode coop avec FTXUI
 */
void afficherHudCoopFtxui(unsigned nbCoups, unsigned nbVies,
                          bool portesOuvertes) {
    string vies;
    for (unsigned i = 0; i < kViesCoop; ++i)
        vies += (i < nbVies) ? "❤️" : "🖤";

    renderFtxui(ftxui::hbox({
        ftxui::text("Coups : " + to_string(nbCoups)),
        ftxui::text(" | Vies equipe : "),
        ftxui::text(vies) | ftxui::color(ftxui::Color::Red),
        ftxui::text(" | Portes : "),
        ftxui::text(portesOuvertes ? "OUVERTES" : "FERMEES")
            | ftxui::color(portesOuvertes ? ftxui::Color::Green
                                          : ftxui::Color::Red),
    }));
}
