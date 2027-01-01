#include "labyrinthe.h"
#include "chemin.h"
#include "constantes.h"

#include <vector>
#include <fstream>
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

/**
 * @brief Retire les espaces et tabulations en debut et en fin de chaine
 */
static string nettoyerLigne(const string & ligne) {
    size_t debut = ligne.find_first_not_of(" \t");
    if (debut == string::npos) return "";
    size_t fin = ligne.find_last_not_of(" \t");
    return ligne.substr(debut, fin - debut + 1);
}

/**
 * @brief Extrait la cle (avant le ':') d'une ligne YAML
 */
static string lireCle(const string & ligne) {
    size_t pos = ligne.find(':');
    if (pos == string::npos) return "";
    return nettoyerLigne(ligne.substr(0, pos));
}

/**
 * @brief Extrait l'entier situe apres le ':' d'une ligne YAML.
 * @param ligne Ligne a analyser (ex: "  ordonnee: 5")
 * @param ok Mis a true si la conversion a reussi
 * @return L'entier lu (0 en cas d'echec)
 */
static unsigned lireEntierApresDeuxPoints(const string & ligne, bool & ok) {
    ok = false;
    size_t pos = ligne.find(':');
    if (pos == string::npos) return 0;
    size_t i = ligne.find_first_not_of(" \t", pos + 1);
    if (i == string::npos) return 0;

    size_t fin = i;
    while (fin < ligne.size() && ligne[fin] >= '0' && ligne[fin] <= '9') ++fin;
    if (fin == i) return 0;

    unsigned valeur = 0;
    for (size_t k = i; k < fin; ++k) {
        valeur = valeur * 10 + (ligne[k] - '0');
    }
    ok = true;
    return valeur;
}

/**
 * @brief Extrait la chaine situee apres le ':' d'une ligne YAML.
 * @param ligne Ligne a analyser (ex: "  titre: La faille")
 * @return La valeur nettoyee (espaces et guillemets enleves)
 */
static string lireChaineApresDeuxPoints(const string & ligne) {
    size_t pos = ligne.find(':');
    if (pos == string::npos) return "";

    string valeur = nettoyerLigne(ligne.substr(pos + 1));
    if (valeur.size() >= 2 &&
        ((valeur.front() == '"'  && valeur.back() == '"') ||
         (valeur.front() == '\'' && valeur.back() == '\'')))
        valeur = valeur.substr(1, valeur.size() - 2);

    return valeur;
}

/**
 * @brief Vérifie qu'une position est dans la grille et n'est pas un mur (voir labyrinthe.h).
 */
bool estValide(const matrice2D & mat, const position & p,
               const parametres & params) {
    return p.ordonnee < mat.size() &&
           p.abscisse < mat[0].size() &&
           mat[p.ordonnee][p.abscisse] != params.symboleMur;
}

/**
 * @brief Charge un niveau depuis un fichier YAML (voir labyrinthe.h).
 */
bool initJeuFichier (const string & nomFichier,
                     matrice2D & mat,
                     position & posJoueur,
                     position & posDrapeau,
                     const parametres & params,
                     unsigned & nbBonus,
                     teleporteurs & tele) {
    ifstream ifs(cheminYaml(nomFichier));
    if (!ifs.is_open()) {
        cerr << "Erreur : fichier niveau introuvable : " << nomFichier << endl;
        return false;
    }

    mat.clear();
    nbBonus = 0;
    tele.actifs = false;
    unsigned nbTele = 0;

    unsigned nbLignes = 0, nbColonnes = 0;
    bool okLignes = false, okColonnes = false;
    bool okOrdJ = false, okAbsJ = false, okOrdD = false, okAbsD = false;
    unsigned nbOrdonneesLues = 0, nbAbscissesLues = 0;
    string section = "";      // "joueur" ou "drapeau"
    bool dansGrille = false;

    string ligneCourante;
    while (getline(ifs, ligneCourante)) {
        // ---------- Metadonnees (avant "grille:") ----------
        if (!dansGrille) {
            const string cle = lireCle(ligneCourante);

            if (cle == "nbLignes") {
                nbLignes = lireEntierApresDeuxPoints(ligneCourante, okLignes);
            }
            else if (cle == "nbColonnes") {
                nbColonnes = lireEntierApresDeuxPoints(ligneCourante, okColonnes);
            }
            else if (cle == "joueur") {
                section = "joueur";
            }
            else if (cle == "drapeau") {
                section = "drapeau";
            }
            else if (cle == "grille") {
                dansGrille = true;
            }
            else if (cle == "ordonnee" || cle == "abscisse") {
                bool ok = false;
                unsigned valeur = lireEntierApresDeuxPoints(ligneCourante, ok);
                if (!ok) continue;

                if (section == "joueur") {
                    if (cle == "ordonnee") {
                        posJoueur.ordonnee = valeur;
                        okOrdJ = true;
                        ++nbOrdonneesLues;
                    }
                    else {
                        posJoueur.abscisse = valeur;
                        okAbsJ = true;
                        ++nbAbscissesLues;
                    }
                }
                else if (section == "drapeau") {
                    if (cle == "ordonnee") {
                        posDrapeau.ordonnee = valeur;
                        okOrdD = true;
                        ++nbOrdonneesLues;
                    }
                    else {
                        posDrapeau.abscisse = valeur;
                        okAbsD = true;
                        ++nbAbscissesLues;
                    }
                }
            }
            continue;
        }

        // ---------- Bloc grille ----------
        string contenu = nettoyerLigne(ligneCourante);
        if (contenu.empty()) continue;

        if (contenu.size() != nbColonnes) {
            cerr << "Erreur : nombre de colonnes incoherent." << endl;
            return false;
        }

        ligne l;
        for (unsigned j = 0; j < contenu.size(); ++j) {
            char c = contenu[j];
            if (c == params.symboleMur || c == params.symboleVide ||
                c == kCle || c == kPorte || c == kGarde ||
                c == kBonus || c == kTeleporteur) {
                l.push_back(c);
                if (c == kBonus) ++nbBonus;
                if (c == kTeleporteur) {
                    ++nbTele;
                    if (nbTele == 1) {
                        tele.entree.abscisse = j;
                        tele.entree.ordonnee = mat.size();
                    }
                    else if (nbTele == 2) {
                        tele.sortie.abscisse = j;
                        tele.sortie.ordonnee = mat.size();
                    }
                }
            }
            else {
                cerr << "Erreur : caractere inattendu dans la grille." << endl;
                return false;
            }
        }
        mat.push_back(l);
    }

    if (!okLignes || !okColonnes || nbLignes == 0 || nbColonnes == 0 ||
        nbOrdonneesLues != 2 || nbAbscissesLues != 2 ||
        !okOrdJ || !okAbsJ || !okOrdD || !okAbsD ||
        mat.size() != nbLignes ||
        (nbTele != 0 && nbTele != 2)) {
        cerr << "Erreur : metadonnees du niveau invalides." << endl;
        return false;
    }
    tele.actifs = (nbTele == 2);

    // Vérification des positions (bornes et cases non-mur)
    if (!estValide(mat, posJoueur, params) || !estValide(mat, posDrapeau, params)) {
        cerr << "Erreur : joueur ou drapeau hors limites ou sur un mur." << endl;
        return false;
    }

    mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleJoueur;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = params.symboleDrapeau;
    return true;
}


/**
 * @brief Compte les cases non-mur voisines (4 directions)
 */
static unsigned voisinsLibres(const matrice2D & mat, unsigned o, unsigned a,
                              char symboleMur) {
    unsigned total = 0;
    for (unsigned k = 0; k < kNbDirections; ++k) {
        int no = o + kDirOrd[k];
        int na = a + kDirAbs[k];
        if (no < 0 || na < 0) continue;
        if (no >= (int)mat.size() || na >= (int)mat[no].size()) continue;
        if (mat[no][na] != symboleMur) ++total;
    }
    return total;
}

/**
 * @brief Vrai si une case peut recevoir un objet : vide, hors chemin direct,
 *        pas dans un cul-de-sac et atteignable porte fermee
 */
static bool caseLibrePourObjet(const matrice2D & mat, unsigned o, unsigned a,
                               const parametres & params,
                               const vector<vector<bool>> & surChemin) {
    if (mat[o][a] != params.symboleVide) return false;
    if (surChemin[o][a]) return false;
    if (voisinsLibres(mat, o, a, params.symboleMur) < kBonusMinVoisins)
        return false;
    return true;
}

/**
 * @brief Génère un labyrinthe aléatoire
 */
void genererLabyrinthe(matrice2D & mat, unsigned nbligne, unsigned nbColumn,
                        position & posJoueur, position & posDrapeau,
                        const parametres & params, unsigned & nbBonus,
                        teleporteurs & tele) {
    // Pour ajouster automatique : au moins 5x5 et toujours impair
    if (nbligne < kDimensionMinimale) nbligne  = kDimensionMinimale;
    if (nbColumn < kDimensionMinimale) nbColumn = kDimensionMinimale;
    if (nbligne % 2 == 0) ++nbligne;
    if (nbColumn % 2 == 0) ++nbColumn;

    // On met des murs partout
    mat.assign(nbligne, ligne(nbColumn, params.symboleMur));

    const vector<int> sautLigne = {-2, 2, 0, 0};
    const vector<int> sautCol   = {0, 0, -2, 2};

    posJoueur = {1, 1};
    mat[1][1] = params.symboleJoueur;

    vector<position> chemin;
    chemin.push_back(posJoueur);

    while (!chemin.empty()) {
        position ici = chemin.back();

        vector<int> dirs = {0, 1, 2, 3};
        for (int k = 3; k > 0; --k) {
            int t = rand() % (k + 1);
            int tmp = dirs[k]; dirs[k] = dirs[t]; dirs[t] = tmp;
        }

        bool avance = false;
        for (int i = 0; i < 4 && !avance; ++i) {
            int d = dirs[i];
            int nl = (int)ici.ordonnee + sautLigne[d];
            int nc = (int)ici.abscisse  + sautCol[d];

            // Case cible intérieure et encore mur => on creuse
            if (nl > 0 && nl < (int)nbligne - 1 &&
                nc > 0 && nc < (int)nbColumn - 1 &&
                mat[nl][nc] == params.symboleMur) {

                unsigned murL = (unsigned)((int)ici.ordonnee + sautLigne[d] / 2);
                unsigned murC = (unsigned)((int)ici.abscisse  + sautCol[d] / 2);
                mat[murL][murC] = params.symboleVide;
                mat[nl][nc]     = params.symboleVide;

                chemin.push_back(position{(unsigned)nc, (unsigned)nl});
                avance = true;
            }
        }
        if (!avance) chemin.pop_back();
    }

    // Nombre de passages en plus, proportionnel a la taille du labyrinthe.
    // On perce des murs interieurs au hasard pour creer des carrefours :
    // ouvrir un mur ne peut jamais rendre le labyrinthe insoluble.
    unsigned nbPassages = (nbligne * nbColumn) / kDiviseurPassages;

    for (unsigned k = 0; k < nbPassages; ++k) {
        unsigned l = 1 + rand() % (nbligne - 2);
        unsigned c = 1 + rand() % (nbColumn - 2);
        // On ne touche ni au joueur ni aux cases deja ouvertes
        if (mat[l][c] == params.symboleMur) {
            mat[l][c] = params.symboleVide;
        }
    }

    mat[0][1] = params.symboleVide;
    bool drapeauPlace = false;
    for (int col = (int)nbColumn - 2; col >= 1; --col) {
        if (mat[nbligne - 2][col] == params.symboleVide) {
            mat[nbligne - 1][col] = params.symboleDrapeau;
            posDrapeau.abscisse = col;
            posDrapeau.ordonnee = nbligne - 1;
            drapeauPlace = true;
            break;
        }
    }
    if (!drapeauPlace) {
        // Cas pathologique : aucune case libre sur l'avant-derniere ligne
        mat[nbligne - 1][1] = params.symboleDrapeau;
        posDrapeau.abscisse = 1;
        posDrapeau.ordonnee = nbligne - 1;
    }

    nbBonus = 0;
    tele.actifs = false;

    // --- Objets aleatoires : cle, porte verrouillee et gardes ---
    // On repere les cases du plus court chemin (distance joueur + distance
    // drapeau == distance optimale). La cle va dans la premiere moitie,
    // la porte dans la seconde : la cle est donc toujours avant la porte.
    int optimal = distanceMinimale(mat, posJoueur, posDrapeau, params);
    if (optimal > 0) {
        struct caseChemin {
            position pos;
            int dist;
        };
        vector<caseChemin> debutChemin, finChemin;

        for (unsigned i = 1; i < nbligne - 1; ++i) {
            for (unsigned j = 1; j < nbColumn - 1; ++j) {
                if (mat[i][j] != params.symboleVide) continue;
                position p;
                p.abscisse = j;
                p.ordonnee = i;
                int dJ = distanceMinimale(mat, posJoueur, p, params);
                if (dJ < 0) continue;
                int dD = distanceMinimale(mat, p, posDrapeau, params);
                if (dD < 0) continue;
                if (dJ + dD != optimal) continue;

                caseChemin cc;
                cc.pos = p;
                cc.dist = dJ;
                if (dJ <= optimal / 2) debutChemin.push_back(cc);
                else                   finChemin.push_back(cc);
            }
        }

        // On note les cases du plus court chemin avant tout placement d'objet,
        // pour que cle, bonus et teleporteurs obligent a devier.
        vector<vector<bool>> surChemin(nbligne,
                                       vector<bool>(nbColumn, false));
        for (const caseChemin & cc : debutChemin)
            surChemin[cc.pos.ordonnee][cc.pos.abscisse] = true;
        for (const caseChemin & cc : finChemin)
            surChemin[cc.pos.ordonnee][cc.pos.abscisse] = true;

        unsigned surface = nbligne * nbColumn;

        // 1) La cle hors chemin direct, choisie avant de fermer la porte :
        //    elle est donc forcement atteignable sans traverser 'D'.
        for (unsigned essai = 0; essai < 300; ++essai) {
            unsigned o = 1 + rand() % (nbligne - 2);
            unsigned a = 1 + rand() % (nbColumn - 2);
            if (mat[o][a] != params.symboleVide) continue;
            if (surChemin[o][a]) continue;
            if (voisinsLibres(mat, o, a, params.symboleMur) < 1) continue;
            if (distanceMinimale(mat, posJoueur, position{a, o}, params) < 0)
                continue;
            mat[o][a] = kCle;
            break;
        }

        // 2) La porte bloque le chemin direct, sans jamais couper l'acces a la cle
        for (unsigned essai = 0; essai < 100 && !finChemin.empty(); ++essai) {
            position posPorte =
                finChemin[rand() % finChemin.size()].pos;
            if (mat[posPorte.ordonnee][posPorte.abscisse] != params.symboleVide)
                continue;
            mat[posPorte.ordonnee][posPorte.abscisse] = params.symboleMur;
            bool cleAtteignable = false;
            for (unsigned i = 1; i < nbligne - 1 && !cleAtteignable; ++i)
                for (unsigned j = 1; j < nbColumn - 1 && !cleAtteignable; ++j)
                    if (mat[i][j] == kCle &&
                        distanceMinimale(mat, posJoueur, position{j, i},
                                         params) >= 0)
                        cleAtteignable = true;
            if (cleAtteignable) {
                mat[posPorte.ordonnee][posPorte.abscisse] = kPorte;
                break;
            }
            mat[posPorte.ordonnee][posPorte.abscisse] = params.symboleVide;
        }

        // 3) Etoiles bonus hors chemin direct (1 a 3 selon la taille)
        unsigned nbBonusVoulu = 1 + surface / kSurfaceParBonus;
        if (nbBonusVoulu > kBonusMax) nbBonusVoulu = kBonusMax;
        for (unsigned essai = 0;
             essai < 200 && nbBonus < nbBonusVoulu; ++essai) {
            unsigned o = 1 + rand() % (nbligne - 2);
            unsigned a = 1 + rand() % (nbColumn - 2);
            if (!caseLibrePourObjet(mat, o, a, params, surChemin)) continue;
            if (distanceMinimale(mat, posJoueur, position{a, o}, params) < 0)
                continue;
            mat[o][a] = kBonus;
            ++nbBonus;
        }

        // 4) Teleporteurs : uniquement sur les grands labyrinthes, hors chemin
        //    direct,Loignes l'un de l'autre et sans cul-de-sac
        if (surface >= kSurfaceMinTeleporteur) {
            for (unsigned essai = 0; essai < 200 && !tele.actifs; ++essai) {
                unsigned o1 = 1 + rand() % (nbligne - 2);
                unsigned a1 = 1 + rand() % (nbColumn - 2);
                unsigned o2 = 1 + rand() % (nbligne - 2);
                unsigned a2 = 1 + rand() % (nbColumn - 2);
                if (o1 == o2 && a1 == a2) continue;
                if (!caseLibrePourObjet(mat, o1, a1, params, surChemin)) continue;
                if (!caseLibrePourObjet(mat, o2, a2, params, surChemin)) continue;
                if (distanceMinimale(mat, position{a1, o1}, position{a2, o2},
                                     params) < (int)kDistanceMinTeleporteur)
                    continue;
                if (distanceMinimale(mat, posJoueur, position{a1, o1},
                                     params) < 0) continue;
                if (distanceMinimale(mat, posJoueur, position{a2, o2},
                                     params) < 0) continue;
                mat[o1][a1] = kTeleporteur;
                mat[o2][a2] = kTeleporteur;
                tele.entree.abscisse = a1;
                tele.entree.ordonnee = o1;
                tele.sortie.abscisse = a2;
                tele.sortie.ordonnee = o2;
                tele.actifs = true;
            }
        }

        // 5) Gardes : hors chemin direct, loin du depart et jamais a cote d'un 'T'
        vector<position> candidatesGardes;
        for (unsigned i = 1; i < nbligne - 1; ++i) {
            for (unsigned j = 1; j < nbColumn - 1; ++j) {
                if (mat[i][j] != params.symboleVide) continue;
                if (surChemin[i][j]) continue;
                if (tele.actifs) {
                    int dT1 = (int)(i > tele.entree.ordonnee
                                    ? i - tele.entree.ordonnee
                                    : tele.entree.ordonnee - i)
                            + (int)(j > tele.entree.abscisse
                                    ? j - tele.entree.abscisse
                                    : tele.entree.abscisse - j);
                    int dT2 = (int)(i > tele.sortie.ordonnee
                                    ? i - tele.sortie.ordonnee
                                    : tele.sortie.ordonnee - i)
                            + (int)(j > tele.sortie.abscisse
                                    ? j - tele.sortie.abscisse
                                    : tele.sortie.abscisse - j);
                    if (dT1 <= 1 || dT2 <= 1) continue;
                }
                position p;
                p.abscisse = j;
                p.ordonnee = i;
                int dJ = distanceMinimale(mat, posJoueur, p, params);
                if (dJ >= (int)kDistanceMinGarde)
                    candidatesGardes.push_back(p);
            }
        }
        unsigned nbGardes = 1 + surface / kSurfaceParGarde;
        if (nbGardes > kGardesMax) nbGardes = kGardesMax;
        for (unsigned g = 0; g < nbGardes &&
                             !candidatesGardes.empty(); ++g) {
            unsigned idx = rand() % candidatesGardes.size();
            position p = candidatesGardes[idx];
            mat[p.ordonnee][p.abscisse] = kGarde;
            candidatesGardes[idx] = candidatesGardes.back();
            candidatesGardes.pop_back();
        }
    }
}

/**
 * @brief Charge un niveau coop : joueur2, pierres '@' et portes 'D'
 *
 * Le parseur distingue les blocs par leur nom (joueur, joueur2, drapeau)
 * au lieu de compter les "ordonnee"/"abscisse" comme dans initJeuFichier().
 * Les positions des pierres et des portes sont gardees dans etat : les
 * cases sont ecrasees par X ou Y quand un joueur se tient dessus.
 */
bool initJeuCoopFichier(const string & nomFichier,
                        matrice2D & mat,
                        position & posJ1,
                        position & posJ2,
                        position & posDrapeau,
                        etatCoop & etat,
                        const parametres & params,
                        unsigned & nbBonus,
                        teleporteurs & tele) {
    ifstream ifs(cheminYaml(nomFichier));
    if (!ifs.is_open()) {
        cerr << "Erreur : fichier coop introuvable : " << nomFichier << endl;
        return false;
    }

    nbBonus = 0;
    tele.actifs = false;
    unsigned nbTele = 0;
    unsigned nbLignes = 0, nbColonnes = 0;
    bool okLignes = false, okColonnes = false;
    bool okOrdJ1 = false, okAbsJ1 = false;
    bool okOrdJ2 = false, okAbsJ2 = false;
    bool okOrdD = false, okAbsD = false;
    string section = "";      // "joueur", "joueur2" ou "drapeau"
    bool dansGrille = false;

    mat.clear();
    etat.pierres.clear();
    etat.portes.clear();
    etat.vies = kViesCoop;
    etat.portesOuvertes = false;

    string ligneCourante;
    while (getline(ifs, ligneCourante)) {

        // ---------- Metadonnees (avant "grille:") ----------
        if (!dansGrille) {
            const string cle = lireCle(ligneCourante);
            if (cle.empty()) continue;

            if (cle == "nbLignes") {
                nbLignes = lireEntierApresDeuxPoints(ligneCourante, okLignes);
            }
            else if (cle == "nbColonnes") {
                nbColonnes = lireEntierApresDeuxPoints(ligneCourante, okColonnes);
            }
            else if (cle == "titre") {
                etat.titre = lireChaineApresDeuxPoints(ligneCourante);
            }
            else if (cle == "lore") {
                etat.lore = lireChaineApresDeuxPoints(ligneCourante);
            }
            else if (cle == "loreFin") {
                etat.loreFin = lireChaineApresDeuxPoints(ligneCourante);
            }
            else if (cle == "loreDefaite") {
                etat.loreDefaite = lireChaineApresDeuxPoints(ligneCourante);
            }
            else if (cle == "joueur") {
                section = "joueur";
            }
            else if (cle == "joueur2") {
                section = "joueur2";
            }
            else if (cle == "drapeau") {
                section = "drapeau";
            }
            else if (cle == "grille") {
                dansGrille = true;
            }
            else if (cle == "ordonnee" || cle == "abscisse") {
                bool ok = false;
                unsigned valeur = lireEntierApresDeuxPoints(ligneCourante, ok);
                if (!ok) continue;

                // Selon la section, on ne remplit PAS la meme position
                if (section == "joueur") {
                    if (cle == "ordonnee") { posJ1.ordonnee = valeur; okOrdJ1 = true; }
                    else                   { posJ1.abscisse  = valeur; okAbsJ1 = true; }
                }
                else if (section == "joueur2") {
                    if (cle == "ordonnee") { posJ2.ordonnee = valeur; okOrdJ2 = true; }
                    else                   { posJ2.abscisse  = valeur; okAbsJ2 = true; }
                }
                else if (section == "drapeau") {
                    if (cle == "ordonnee") { posDrapeau.ordonnee = valeur; okOrdD = true; }
                    else                   { posDrapeau.abscisse  = valeur; okAbsD = true; }
                }
            }
            continue;
        }

        // ---------- Bloc grille ----------
        string contenu = nettoyerLigne(ligneCourante);
        if (contenu.empty()) continue;

        if (contenu.size() != nbColonnes) {
            cerr << "Erreur : nombre de colonnes incoherent." << endl;
            return false;
        }

        ligne l;
        for (unsigned j = 0; j < contenu.size(); ++j) {
            char c = contenu[j];

            if (c == params.symboleMur || c == params.symboleVide ||
                c == kCle || c == kPorte || c == kGarde ||
                c == kBonus || c == kTeleporteur) {
                l.push_back(c);
                if (c == kBonus) ++nbBonus;
                if (c == kTeleporteur) {
                    ++nbTele;
                    if (nbTele == 1) {
                        tele.entree.abscisse = j;
                        tele.entree.ordonnee = mat.size();
                    }
                    else if (nbTele == 2) {
                        tele.sortie.abscisse = j;
                        tele.sortie.ordonnee = mat.size();
                    }
                }
            }
            else if (c == kPierre) {
                l.push_back(c);
                position p;
                p.abscisse = j;
                p.ordonnee = mat.size();   // la ligne n'est pas encore ajoutee
                etat.pierres.push_back(p);
            }
            else {
                cerr << "Erreur : caractere inattendu dans la grille coop." << endl;
                return false;
            }
        }

        // On repere les portes de cette ligne
        for (unsigned j = 0; j < l.size(); ++j) {
            if (l[j] == kPorte) {
                position p;
                p.abscisse = j;
                p.ordonnee = mat.size();
                etat.portes.push_back(p);
            }
        }
        mat.push_back(l);
    }

    if (!okLignes || !okColonnes || nbLignes == 0 || nbColonnes == 0 ||
        !okOrdJ1 || !okAbsJ1 || !okOrdJ2 || !okAbsJ2 || !okOrdD || !okAbsD ||
        mat.size() != nbLignes ||
        (nbTele != 0 && nbTele != 2)) {
        cerr << "Erreur : metadonnees du niveau coop invalides." << endl;
        return false;
    }
    tele.actifs = (nbTele == 2);

    if (!estValide(mat, posJ1, params) ||
        !estValide(mat, posJ2, params) ||
        !estValide(mat, posDrapeau, params)) {
        cerr << "Erreur : joueur, soutien ou drapeau sur un mur." << endl;
        return false;
    }

    mat[posJ1.ordonnee][posJ1.abscisse] = params.symboleJoueur;
    mat[posJ2.ordonnee][posJ2.abscisse] = params.symboleJoueur2;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = params.symboleDrapeau;

    return true;
}
