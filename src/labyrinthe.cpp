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
 * @brief Extrait l'entier situé après le ':' d'une ligne YAML.
 * @param ligne Ligne à analyser (ex: "  ordonnee: 5")
 * @param ok Mis à true si la conversion a réussi
 * @return L'entier lu (0 en cas d'échec)
 */
static int lireEntierApresDeuxPoints(const string & ligne, bool & ok) {
    ok = false;
    size_t pos = ligne.find(':');
    if (pos == string::npos) return 0;
    size_t i = pos + 1;
    while (i < ligne.size() && (ligne[i] == ' ' || ligne[i] == '\t')) ++i;
    if (i >= ligne.size()) return 0;

    size_t fin = i;
    while (fin < ligne.size() && ligne[fin] >= '0' && ligne[fin] <= '9') ++fin;
    if (fin == i) return 0;

    try {
        int valeur = stoi(ligne.substr(i, fin - i));
        ok = true;
        return valeur;
    }
    catch (...) {
        return 0;
    }
}

/**
 * @brief Charge un niveau depuis un fichier YAML (voir labyrinthe.h).
 */
bool initJeuFichier (const string & nomFichier,
                     matrice2D & mat,
                     position & posJoueur,
                     position & posDrapeau,
                     const parametres & params) {
    ifstream ifs(cheminYaml(nomFichier));
    if (!ifs.is_open()) {
        cerr << "Erreur : fichier niveau introuvable : " << nomFichier << endl;
        return false;
    }

    int nbLignes = 0, nbColonnes = 0;
    bool okLignes = false, okColonnes = false;
    bool okOrdJ = false, okAbsJ = false, okOrdD = false, okAbsD = false;
    bool dansGrille = false;
    int nbOrdonneesLues = 0, nbAbscissesLues = 0;

    string ligneCourante;
    while (getline(ifs, ligneCourante)) {
        // Lecture des métadonnées (avant le bloc grille)
        if (!dansGrille) {
            bool ok = false;
            if (ligneCourante.find("nbLignes") != string::npos) {
                nbLignes = lireEntierApresDeuxPoints(ligneCourante, okLignes);
            }
            else if (ligneCourante.find("nbColonnes") != string::npos) {
                nbColonnes = lireEntierApresDeuxPoints(ligneCourante, okColonnes);
            }
            else if (ligneCourante.find("ordonnee") != string::npos) {
                int v = lireEntierApresDeuxPoints(ligneCourante, ok);
                if (ok) {
                    if (nbOrdonneesLues == 0) {
                        posJoueur.ordonnee = static_cast<unsigned>(v);
                        okOrdJ = true;
                    } else {
                        posDrapeau.ordonnee = static_cast<unsigned>(v);
                        okOrdD = true;
                    }
                    ++nbOrdonneesLues;
                }
            }
            else if (ligneCourante.find("abscisse") != string::npos) {
                int v = lireEntierApresDeuxPoints(ligneCourante, ok);
                if (ok) {
                    if (nbAbscissesLues == 0) {
                        posJoueur.abscisse = static_cast<unsigned>(v);
                        okAbsJ = true;
                    } else {
                        posDrapeau.abscisse = static_cast<unsigned>(v);
                        okAbsD = true;
                    }
                    ++nbAbscissesLues;
                }
            }
            else if (ligneCourante.find("grille") != string::npos) {
                dansGrille = true;
            }
            continue;
        }

        // Lecture du bloc grille : on ignore les lignes vides
        if (ligneCourante.empty()) continue;

        if (ligneCourante.size() < 2) {
            cerr << "Erreur : ligne de grille trop courte." << endl;
            return false;
        }
        string contenu = ligneCourante.substr(2);
        if (static_cast<int>(contenu.size()) != nbColonnes) {
            cerr << "Erreur : nombre de colonnes incoherent." << endl;
            return false;
        }

        ligne l;
        for (char c : contenu) {
            if (c == '#') l.push_back(params.symboleMur);
            else if (c == ' ') l.push_back(params.symboleVide);
            else if (c == kCle || c == kPorte || c == kGarde) l.push_back(c);
            else {
                cerr << "Erreur : caractere inattendu dans la grille." << endl;
                return false;
            }
        }
        mat.push_back(l);
    }

    if (!okLignes || !okColonnes || nbLignes <= 0 || nbColonnes <= 0 ||
        !okOrdJ || !okAbsJ || !okOrdD || !okAbsD ||
        static_cast<int>(mat.size()) != nbLignes) {
        cerr << "Erreur : metadonnees du niveau invalides." << endl;
        return false;
    }

    // Vérification des positions (bornes et cases non-mur)
    auto positionValide = [&](const position & p) -> bool {
        return p.ordonnee < mat.size() &&
               p.abscisse < mat[0].size() &&
               mat[p.ordonnee][p.abscisse] != params.symboleMur;
    };
    if (!positionValide(posJoueur) || !positionValide(posDrapeau)) {
        cerr << "Erreur : joueur ou drapeau hors limites ou sur un mur." << endl;
        return false;
    }

    mat[posJoueur.ordonnee][posJoueur.abscisse] = params.symboleJoueur;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse] = params.symboleDrapeau;
    return true;
}


/**
 * @brief Initialise une grille de labyrinthe fixe (voir labyrinthe.h)
 */
void initLabyFixe(matrice2D & mat) {
    const char* rows[] = {
        "###########",
        "#X #      #",
        "## ########",
        "#         #",
        "#####  ####",
        "#         #",
        "### #######",
        "#        O#",
        "###########"
    };
    int nbRows = 9;
    int nbCols = 11;
    mat.clear();
    for (int i = 0; i < nbRows; ++i) {
        ligne l;
        for (int j = 0; j < nbCols; ++j) l.push_back(rows[i][j]);
        mat.push_back(l);
    }
}

/**
 * @brief Vérifie qu'une case se trouve à l'intérieur du labyrinthe (voir labyrinthe.h)
 */
bool estValide(int ord, int abs, unsigned nbLignes, unsigned nbColonnes) {
    return ord > 0 && ord < (int)nbLignes - 1 &&
        abs > 0 && abs < (int)nbColonnes - 1;
}

/**
 * @brief Génère un labyrinthe aléatoire
 */
void genererLabyrinthe(matrice2D & mat, unsigned nbligne, unsigned nbColumn,
                        position & posJoueur, position & posDrapeau,
                        const parametres & params) {
    // On met des murs partout
    mat.assign(nbligne, ligne(nbColumn, params.symboleMur));

    // On utilise une graine aléatoire
    srand(time(nullptr));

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
    for (int col = (int)nbColumn - 2; col >= 1; --col) {
        if (mat[nbligne - 2][col] == params.symboleVide) {
            mat[nbligne - 1][col] = params.symboleDrapeau;
            posDrapeau = {(unsigned)col, nbligne - 1};
            break;
        }
    }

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

        if (!debutChemin.empty() && !finChemin.empty()) {
            position posCle =
                debutChemin[rand() % debutChemin.size()].pos;
            position posPorte =
                finChemin[rand() % finChemin.size()].pos;
            mat[posCle.ordonnee][posCle.abscisse] = kCle;
            mat[posPorte.ordonnee][posPorte.abscisse] = kPorte;
        }

        // On note les cases du plus court chemin : les gardes ne doivent
        // pas bloquer l'itineraire direct joueur -> drapeau.
        vector<vector<bool>> surChemin(nbligne,
                                       vector<bool>(nbColumn, false));
        for (const caseChemin & cc : debutChemin)
            surChemin[cc.pos.ordonnee][cc.pos.abscisse] = true;
        for (const caseChemin & cc : finChemin)
            surChemin[cc.pos.ordonnee][cc.pos.abscisse] = true;

        // Gardes : cases accessibles, hors chemin direct et assez eloignees
        vector<position> candidatesGardes;
        for (unsigned i = 1; i < nbligne - 1; ++i) {
            for (unsigned j = 1; j < nbColumn - 1; ++j) {
                if (mat[i][j] != params.symboleVide) continue;
                if (surChemin[i][j]) continue;
                position p;
                p.abscisse = j;
                p.ordonnee = i;
                int dJ = distanceMinimale(mat, posJoueur, p, params);
                if (dJ >= (int)kDistanceMinGarde)
                    candidatesGardes.push_back(p);
            }
        }
        for (unsigned g = 0; g < kGardesAleatoires &&
                             !candidatesGardes.empty(); ++g) {
            unsigned idx = rand() % candidatesGardes.size();
            position p = candidatesGardes[idx];
            mat[p.ordonnee][p.abscisse] = kGarde;
            candidatesGardes[idx] = candidatesGardes.back();
            candidatesGardes.pop_back();
        }
    }
}
