#include "coop.h"
#include "affichage.h"
#include "chemin.h"
#include "constantes.h"
#include "jeu.h"
#include "labyrinthe.h"

#include <cctype>
#include <string>
#include <vector>

using namespace std;

// ============================================================
// MODE COOP : agent + soutien, pierres magiques et portes
// ============================================================

/** @brief Compare deux positions */
static bool memeCase(const position & a, const position & b) {
    return a.abscisse == b.abscisse && a.ordonnee == b.ordonnee;
}

/** @brief Compare des coordonnees (int) avec une position */
static bool memeCaseCoord(int abs, int ord, const position & p) {
    return abs == (int)p.abscisse && ord == (int)p.ordonnee;
}

/** @brief Vrai si un joueur se tient sur une pierre magique */
static bool estSurPierre(const position & p, const etatCoop & etat) {
    for (unsigned i = 0; i < etat.pierres.size(); ++i)
        if (memeCase(p, etat.pierres[i])) return true;
    return false;
}

/**
 * @brief Calcule la case visee par une touche (pour savoir si un joueur
 *        essaye de marcher sur l'autre)
 * @return true si la touche est bien une touche de deplacement
 */
static bool caseVisee(const position & pos, char touche,
                      const parametres & params, int & abs, int & ord) {
    char t = (char)tolower((unsigned char)touche);
    abs = (int)pos.abscisse;
    ord = (int)pos.ordonnee;

    if (t == params.toucheGauche)      --abs;
    else if (t == params.toucheHaut)   --ord;
    else if (t == params.toucheDroite) ++abs;
    else if (t == params.toucheBas)    ++ord;
    else return false;

    return true;
}

/** @brief Vrai si un garde est sur une case voisine (4 directions) */
static bool gardeToucheJoueur(const vector<position> & gardes,
                              const position & joueur) {
    for (unsigned i = 0; i < gardes.size(); ++i) {
        int ecartAbs = (int)gardes[i].abscisse - (int)joueur.abscisse;
        int ecartOrd = (int)gardes[i].ordonnee - (int)joueur.ordonnee;
        if (ecartAbs < 0) ecartAbs = -ecartAbs;
        if (ecartOrd < 0) ecartOrd = -ecartOrd;

        if (ecartAbs + ecartOrd == kDistanceContact) return true;
    }
    return false;
}

/**
 * @brief Recalcule l'etat des portes et remet les pierres en place
 *
 * Les portes sont ouvertes des qu'au moins une pierre est occupee par
 * un joueur. Une porte ne se referme pas si un joueur est encore dessus.
 */
static void appliquerPierresEtPortes(matrice2D & mat, etatCoop & etat,
                                     const position & p1, const position & p2,
                                     const parametres & params) {
    bool unePierreEstPressee = false;
    for (unsigned i = 0; i < etat.pierres.size(); ++i) {
        if (memeCase(p1, etat.pierres[i]) || memeCase(p2, etat.pierres[i]))
            unePierreEstPressee = true;
    }
    etat.portesOuvertes = unePierreEstPressee;

    for (const position & porte : etat.portes) {
        if (unePierreEstPressee) {
            if (!memeCase(porte, p1) && !memeCase(porte, p2))
                mat[porte.ordonnee][porte.abscisse] = params.symboleVide;
        }
        else if (!memeCaseCoord(porte.abscisse, porte.ordonnee, p1) &&
                 !memeCaseCoord(porte.abscisse, porte.ordonnee, p2)) {
            mat[porte.ordonnee][porte.abscisse] = kPorte;
        }
    }

    // Apres un deplacement, la case quittee a ete remise a ' ' :
    // on redessine les pierres qui ne sont plus occupees.
    for (unsigned i = 0; i < etat.pierres.size(); ++i) {
        const position & pierre = etat.pierres[i];
        if (!memeCase(pierre, p1) && !memeCase(pierre, p2))
            mat[pierre.ordonnee][pierre.abscisse] = kPierre;
    }
}

/**
 * @brief Boucle de jeu du mode coop
 * @return true si l'agent a atteint le drapeau, false si l'equipe a perdu
 */
static bool boucleJeuCoop(matrice2D & mat, position & posJ1,
                          position & posJ2, const position & posDrapeau,
                          const parametres & params, etatCoop & etat,
                          unsigned & nbCoupsTotal, unsigned nbBonus,
                          const teleporteurs & tele, score & resultat) {
    int nbCoup = 0;
    unsigned tours = 0;
    bool aLaCle = false;
    unsigned itemsRamasses = 0;

    unsigned casesLibres = 0;
    for (unsigned i = 0; i < mat.size(); ++i)
        for (unsigned j = 0; j < mat[i].size(); ++j)
            if (mat[i][j] != params.symboleMur) ++casesLibres;

    const position departJ1 = posJ1;
    const position departJ2 = posJ2;

    // Le joueur 2 utilise les memes regles de deplacement, mais avec
    // ses propres touches et son propre symbole.
    parametres paramsJ2 = params;
    paramsJ2.toucheHaut    = params.toucheHaut2;
    paramsJ2.toucheBas     = params.toucheBas2;
    paramsJ2.toucheGauche  = params.toucheGauche2;
    paramsJ2.toucheDroite  = params.toucheDroite2;
    paramsJ2.symboleJoueur = params.symboleJoueur2;

    vector<position> gardes;
    for (unsigned i = 0; i < mat.size(); ++i)
        for (unsigned j = 0; j < mat[0].size(); ++j)
            if (mat[i][j] == kGarde) {
                position p;
                p.abscisse = j;
                p.ordonnee = i;
                gardes.push_back(p);
            }

    clearScreen();

    while (true) {
        appliquerPierresEtPortes(mat, etat, posJ1, posJ2, params);

        // Un joueur sur une pierre apparait en jaune : la pierre s'allume.
        parametres affichage = params;
        affichage.couleurJoueur  = estSurPierre(posJ1, etat) ? kJaune : kRouge;
        affichage.couleurJoueur2 = estSurPierre(posJ2, etat) ? kJaune : kCyan;

        afficheMatrice2D(mat, affichage);
        afficherHUDCoop((unsigned)nbCoup, etat.vies,
                        etat.portesOuvertes);

        char c = getch();
        int nbCoupAvant = nbCoup;
        bool contactDeplacement = false;
        bool aBougeJ1 = false;
        int absVisee = 0, ordVisee = 0;

        // Une seule touche suffit : on la donne au joueur concerne.
        if (caseVisee(posJ1, c, params, absVisee, ordVisee)) {
            aBougeJ1 = true;
            if (!memeCaseCoord(absVisee, ordVisee, posJ2))
                bougeJeton(mat, c, posJ1, nbCoup, params,
                           aLaCle, contactDeplacement);
        }
        else if (caseVisee(posJ2, c, paramsJ2, absVisee, ordVisee)) {
            if (!memeCaseCoord(absVisee, ordVisee, posJ1))
                bougeJeton(mat, c, posJ2, nbCoup, paramsJ2,
                           aLaCle, contactDeplacement);
        }

        if (nbCoup != nbCoupAvant) {
            itemsRamasses += ramasserBonus(mat, posJ1, params);
            itemsRamasses += ramasserBonus(mat, posJ2, paramsJ2);
            appliquerTeleporteur(mat, posJ1, tele, params);
            appliquerTeleporteur(mat, posJ2, tele, paramsJ2);
        }

        bool contact = contactDeplacement;

        // Les gardes avancent sur un compteur global de tours
        if (!contact && nbCoup != nbCoupAvant) {
            ++tours;
            if (tours % kCadenceGarde == 0) {
                vector<position> joueurs;
                joueurs.push_back(posJ1);
                joueurs.push_back(posJ2);
                for (unsigned i = 0; i < gardes.size(); ++i) {
                    if (deplaceGarde(mat, gardes[i], joueurs, params)) {
                        contact = true;
                        break;
                    }
                }
            }
        }

        if (contact) {
            if (contactDeplacement) {
                // Le joueur a fonce sur un garde
                if (aBougeJ1) perdreVie(mat, posJ1, departJ1, etat.vies, params);
                else          perdreVie(mat, posJ2, departJ2, etat.vies, paramsJ2);
            }
            else {
                // Un garde a attrape un des deux joueurs
                if (gardeToucheJoueur(gardes, posJ1))
                    perdreVie(mat, posJ1, departJ1, etat.vies, params);
                else if (gardeToucheJoueur(gardes, posJ2))
                    perdreVie(mat, posJ2, departJ2, etat.vies, paramsJ2);
            }

            if (etat.vies == 0) {
                afficheMatrice2D(mat, affichage);
                afficherMessage("Capture ! L'equipe n'a plus de vies.");
                return false;
            }
        }

        clearScreen();

        // Victoire : l'agent touche le drapeau, le soutien est encore vivant
        if (memeCase(posJ1, posDrapeau)) break;
    }

    appliquerPierresEtPortes(mat, etat, posJ1, posJ2, params);
    afficheMatrice2D(mat, params);
    afficherMessage("Bravo ! Vous avez atteint le drapeau en "
                    + to_string(nbCoup) + " deplacements.");
    afficherMessage("Le soutien a maintenu les pierres magiques : mission accomplie.");

    nbCoupsTotal = static_cast<unsigned>(nbCoup);
    const int coupsOptimaux = distanceMinimale(mat, posJ1, posDrapeau, params);
    resultat.points = calculerScore(casesLibres, coupsOptimaux, nbCoup,
                                    kViesCoop - etat.vies,
                                    itemsRamasses, nbBonus);
    resultat.nbCoups = nbCoup;
    resultat.nbOptimaux = coupsOptimaux > 0 ? coupsOptimaux : 0;
    return true;
}

/**
 * @brief Lance le mode coop (voir coop.h)
 */
void lancerPartieCoop() {
    const string pseudo = demanderPseudo();
    parametres params;
    initParams(params, "config.yaml");

    matrice2D mat;
    position posJ1, posJ2, posDrapeau;
    etatCoop etat;
    unsigned nbBonus = 0;
    teleporteurs tele;

    if (!initJeuCoopFichier("coop.yaml", mat, posJ1, posJ2,
                            posDrapeau, etat, params, nbBonus, tele)) {
        afficherMessage("Impossible de charger coop.yaml. Retour au menu.");
        return;
    }

    afficherLore(etat.lore);

    unsigned nbCoups = 0;
    score resultat;
    const bool victoire = boucleJeuCoop(mat, posJ1, posJ2, posDrapeau,
                                        params, etat, nbCoups,
                                        nbBonus, tele, resultat);
    if (victoire) {
        afficherLore(etat.loreFin);   // Aliénor revient chercher sa soeur
        finDePartie(resultat, etat.titre, pseudo);
    }
    else {
        afficherLore(etat.loreDefaite);
    }
}
