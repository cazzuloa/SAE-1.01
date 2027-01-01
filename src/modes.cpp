#include "modes.h"
#include "affichage.h"
#include "chemin.h"
#include "constantes.h"
#include "jeu.h"
#include "labyrinthe.h"
#include "type.h"

#include <fstream>
#include <string>
#include <vector>

using namespace std;

// On met des struct et certaine fonction dans un namespace
// Pour éviter que se soit export vers les autres .Cpp et que
// cela fasse des problèmes de conflit
namespace {

/** @brief Un niveau du manifeste, avec son titre et son texte de lore */
struct niveauCampagne {
    std::string fichier;
    std::string titre;
    std::string lore;
};

/** @brief Contenu du manifeste data/yaml/campagne.yaml */
struct campagne {
    std::string loreFin;
    std::string loreDefaite;
    std::vector<niveauCampagne> niveaux;
};

/** @brief Nettoie une valeur YAML (espaces et guillemets eventuels) */
std::string nettoyerValeur(std::string valeur) {
    size_t debut = valeur.find_first_not_of(" \t");
    if (debut == std::string::npos) return "";
    size_t fin = valeur.find_last_not_of(" \t");
    valeur = valeur.substr(debut, fin - debut + 1);

    if (valeur.size() >= 2 &&
        ((valeur.front() == '"'  && valeur.back() == '"') ||
         (valeur.front() == '\'' && valeur.back() == '\'')))
        valeur = valeur.substr(1, valeur.size() - 2);

    return valeur;
}

/**
 * @brief Charge le manifeste de campagne
 *
 * Si campagne.yaml est absent, on retombe sur l'ancien fonctionnement
 * (niveau1.yaml, niveau2.yaml, ... avec lore_prologue / lore_entreN).
 */
campagne chargerCampagne() {
    campagne resultat;
    std::ifstream flux(cheminYaml("campagne.yaml"));

    if (!flux.is_open()) {
        for (unsigned n = 1; ; ++n) {
            const std::string fichier = "niveau" + std::to_string(n) + ".yaml";
            std::ifstream test(cheminYaml(fichier));
            if (!test.is_open()) break;

            niveauCampagne niv;
            niv.fichier = fichier;
            niv.titre   = "Niveau " + std::to_string(n);
            niv.lore    = (n == 1) ? "lore_prologue.txt"
                                : "lore_entre" + std::to_string(n) + ".txt";
            resultat.niveaux.push_back(niv);
        }
        resultat.loreFin     = "lore_fin.txt";
        resultat.loreDefaite = "lore_defaite.txt";
        return resultat;
    }

    niveauCampagne * courant = nullptr;
    std::string ligne;
    while (std::getline(flux, ligne)) {
        if (ligne.find("- fichier:") != std::string::npos) {
            niveauCampagne niv;
            size_t pos = ligne.find(':');
            if (pos != std::string::npos)
                niv.fichier = nettoyerValeur(ligne.substr(pos + 1));
            resultat.niveaux.push_back(niv);
            courant = &resultat.niveaux.back();
            continue;
        }

        size_t pos = ligne.find(':');
        if (pos == std::string::npos) continue;

        const std::string cle = nettoyerValeur(ligne.substr(0, pos));
        const std::string valeur = nettoyerValeur(ligne.substr(pos + 1));

        if (cle == "niveaux") continue;

        if (courant == nullptr) {
            if (cle == "loreFin")          resultat.loreFin = valeur;
            else if (cle == "loreDefaite") resultat.loreDefaite = valeur;
        }
        else {
            if (cle == "fichier") courant->fichier = valeur;
            else if (cle == "titre") courant->titre = valeur;
            else if (cle == "lore")  courant->lore = valeur;
        }
    }

    if (resultat.loreFin.empty())     resultat.loreFin = "lore_fin.txt";
    if (resultat.loreDefaite.empty()) resultat.loreDefaite = "lore_defaite.txt";
    return resultat;
}

} // namespace

void lancerPartie(){
    viderEntree();          // l'Entree eventuelle apres le chiffre du menu
    const string pseudo = demanderPseudo();

    unsigned nbLignes = kNbLignesDefaut, nbColonnes = kNbColonnesDefaut;
    string saisie;

    lireLigne("Nombre de lignes (impaire, " + to_string(kDimensionMinimale)
                  + " a 15, Entree = " + to_string(kNbLignesDefaut) + ") : ", saisie);
    nbLignes = lireEntier(saisie, kNbLignesDefaut);

    lireLigne("Nombre de colonnes (impaire, " + to_string(kDimensionMinimale)
                  + " a 61, Entree = " + to_string(kNbColonnesDefaut) + ") : ", saisie);
    nbColonnes = lireEntier(saisie, kNbColonnesDefaut);

    parametres params;
    initParams(params, "config.yaml");

    matrice2D mat;
    position posJoueur, posDrapeau;
    unsigned nbBonus = 0;
    teleporteurs tele;
    genererLabyrinthe(mat, nbLignes, nbColonnes, posJoueur, posDrapeau,
                      params, nbBonus, tele);

    // Dimensions reellement utilisees apres ajustement
    unsigned nbViesRestantes = 0, pointsNiveau = 0;
    boucleJeu(mat, posJoueur, posDrapeau, params,
              "Aleatoire " + to_string(mat.size()) + "x" + to_string(mat[0].size()),
              pseudo, nbBonus, tele, kViesInitiales,
              nbViesRestantes, pointsNiveau);
}

/**
 * @brief Lance une partie depuis un fichier de niveau YAML
 */
bool lancerPartieFichier(const string & nomFichier, const string & pseudo) {
    const string pseudoPartie = pseudo.empty() ? demanderPseudo() : pseudo;

    parametres params;
    initParams(params, "config.yaml");

    matrice2D mat;
    position posJoueur, posDrapeau;
    unsigned nbBonus = 0;
    teleporteurs tele;

    if (!initJeuFichier(nomFichier, mat, posJoueur, posDrapeau, params,
                        nbBonus, tele)) {
        afficherMessage("Impossible de charger le niveau. Retour au menu.");
        return false;
    }

    unsigned nbViesRestantes = 0, pointsNiveau = 0;
    return boucleJeu(mat, posJoueur, posDrapeau, params, nomFichier,
                     pseudoPartie, nbBonus, tele, kViesInitiales,
                     nbViesRestantes, pointsNiveau);
}

/**
 * @brief Lance une partie en mode campagne
 *
 * L'ordre des niveaux, leur titre et leur texte de lore sont lus dans
 * data/yaml/campagne.yaml. Chaque niveau passe par lancerPartieFichier(),
 * donc l'affichage est identique a celui des autres modes.
 *
 * La campagne s'arrete si un niveau est perdu ou ne peut pas etre charge.
 * Le texte de fin n'est affiche que si tous les niveaux sont gagnes.
 */
void lancerPartieCampagne() {
    const campagne laCampagne = chargerCampagne();
    const string pseudo = demanderPseudo();

    for (const niveauCampagne & niv : laCampagne.niveaux) {
        if (!niv.lore.empty()) afficherLore(niv.lore);

        const string titre = niv.titre.empty() ? niv.fichier : niv.titre;
        afficherMessage("===== " + titre + " =====");

        if (!lancerPartieFichier(niv.fichier, pseudo)) {
            afficherLore(laCampagne.loreDefaite);
            afficherMessage("La légende s'arrête ici.");
            return;
        }
    }

    afficherLore(laCampagne.loreFin);
    afficherMessage("Campagne terminee ! Bravo !");
}

/**
 * @brief Lance le mode Infernale : labyrinthes croissants, vies conservees,
 *        points cumules jusqu'a la defaite (voir jeu.h)
 */
void lancerPartieInfernale() {
    const string pseudo = demanderPseudo();

    parametres params;
    initParams(params, "config.yaml");
    params.tailleMur = kTailleMurInfernale;

    unsigned nbVies = kViesInitiales;
    unsigned pointsCumules = 0;
    unsigned niveauxGagnes = 0;
    unsigned taille = 0;

    while (nbVies > 0) {
        unsigned nbLignes   = kInfernaleLignesDepart + taille * kInfernalePasLignes;
        unsigned nbColonnes = kInfernaleColonnesDepart + taille * kInfernalePasColonnes;
        if (nbLignes > kInfernaleLignesMax)   nbLignes   = kInfernaleLignesMax;
        if (nbColonnes > kInfernaleColonnesMax) nbColonnes = kInfernaleColonnesMax;

        matrice2D mat;
        position posJoueur, posDrapeau;
        unsigned nbBonus = 0;
        teleporteurs tele;
        genererLabyrinthe(mat, nbLignes, nbColonnes, posJoueur, posDrapeau,
                          params, nbBonus, tele);

        afficherMessage("===== Infernale - Etage " + to_string(niveauxGagnes + 1)
                        + " (" + to_string(mat.size()) + "x"
                        + to_string(mat[0].size()) + ") =====");

        unsigned nbViesRestantes = 0, pointsNiveau = 0;
        const bool gagne = boucleJeu(mat, posJoueur, posDrapeau, params,
                                     "Infernale etage " + to_string(niveauxGagnes + 1),
                                     pseudo, nbBonus, tele, nbVies,
                                     nbViesRestantes, pointsNiveau, false);
        pointsCumules += pointsNiveau;
        nbVies = nbViesRestantes;
        if (!gagne) break;

        ++niveauxGagnes;
        ++taille;
        attendreEntree();
    }

    afficherMessage("===== FIN DE L'INFERRENALE =====");
    afficherMessage("Etages franchis : " + to_string(niveauxGagnes)
                    + " | Points cumules : " + to_string(pointsCumules));

    score cumul;
    cumul.points = pointsCumules;
    cumul.nbCoups = 0;
    cumul.nbOptimaux = 0;
    finDePartie(cumul, "Infernale (" + to_string(niveauxGagnes) + " etages)",
                pseudo);
}
