#ifndef JEU_H
#define JEU_H

#include "type.h"

#include <map>
#include <string>

/**
 * @brief getch
 * @return la touche frappée (lecture brute, sans echo)
 * @author Alain Casali
 */
char getch();

/**
 * @brief Charge une configuration depuis un fichier YAML simple
 *
 * Format attendu : une paire "cle: valeur" par ligne. Si le fichier
 * n'existe pas, la configuration par défaut est retournée. Les clés
 * absentes du fichier conservent leur valeur par défaut.
 *
 * @param nomFichier Nom du fichier YAML à lire
 * @param configDefaut Configuration utilisée si le fichier est absent
 * @return La configuration complète (lue + valeurs par défaut)
 */
std::map<std::string, char> chargerConfigYAML (
    const std::string & nomFichier,
    const std::map<std::string, char> & configDefaut);

/**
 * @brief Initialise les paramètres de jeu depuis un fichier YAML
 *
 * Appelle chargerConfigYAML(nomFichierConfig, kConfigDefaut). Si le
 * fichier est absent, le jeu démarre avec les valeurs par défaut.
 *
 * @param params Paramètres à remplir
 * @param nomFichierConfig Nom du fichier de configuration
 */
void initParams (parametres & params, const std::string & nomFichierConfig);

/**
 * @brief initMat
 * @param mat Grille à initialiser
 * @param nbligne Nombre de lignes
 * @param nbColumn Nombre de colonnes
 * @param positionJoueur Position du joueur (sortie)
 * @param posDrapeau Position du drapeau (sortie)
 * @param params Paramètres de jeu (symboles personnalisés)
 * @note Prog10, ex2 / Prog13, ex3
 */
void initMat(matrice2D & mat, unsigned nbligne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau,
             const parametres & params);

/**
 * @brief bougeJeton
 * @param mat Grille de jeu (modifiée)
 * @param deplacement Touche frappée (minuscule ou majuscule)
 * @param pos Position du joueur (modifiée si déplacement valide)
 * @param nbCoup Compteur de coups (incrémenté seulement si déplacement valide)
 * @param params Paramètres de jeu (touches et symboles personnalisés)
 * @param aLaCle Vrai si le joueur possède la clé (mis à jour en ramassant K ou en ouvrant D)
 * @param contactGarde Passe à true si le joueur fonce sur un garde (contact)
 * @note Prog10, ex2, ex3 / Prog13, ex3
 */
void bougeJeton(matrice2D & mat, char deplacement, position & pos,
                int & nbCoup, const parametres & params, bool & aLaCle,
                bool & contactGarde);

/**
 * @brief Déplace un garde d'une case vers le joueur le plus proche
 *
 * En solo, la liste contient un seul joueur. En coop, elle en contient deux :
 * le garde poursuit celui qui est le plus proche (BFS) et évite de marcher
 * sur l'autre. Un mur, une porte, une clé, le drapeau ou un autre garde
 * ne sont pas franchissables.
 *
 * @param mat Grille de jeu (modifiée si le garde avance)
 * @param posGarde Position du garde (modifiée si le garde avance)
 * @param joueurs Liste des positions des joueurs (1 en solo, 2 en coop)
 * @param params Paramètres de jeu (symbole du mur)
 * @return true si le garde est au contact d'un joueur (collision), false sinon
 */
bool deplaceGarde(matrice2D & mat, position & posGarde,
                  const std::vector<position> & joueurs,
                  const parametres & params);

/**
 * @brief Lance une partie en mode labyrinthe aléatoire
 */
void lancerPartie();

/**
 * @brief Lance une partie en mode campagne
 *
 * Joue la suite de niveaux declaree dans data/yaml/campagne.yaml. Chaque
 * niveau utilise lancerPartieFichier(), donc l'affichage (y compris les
 * murs 3x3) est identique a celui des autres modes. Le manifeste associe
 * aussi chaque niveau a son texte de lore. La campagne s'arrete sur une
 * defaite, un chargement impossible, ou a la fin de la liste.
 */
void lancerPartieCampagne();

/**
 * @brief Lance une partie depuis un fichier de niveau YAML
 * @param nomFichier Nom du fichier (ex: "niveau1.yaml" ou
 *                   "data/yaml/niveau1.yaml")
 * @return true si le niveau a ete gagne, false en cas de defaite ou de
 *         chargement impossible
 */
bool lancerPartieFichier(const std::string & nomFichier);

/**
 * @brief Lance une partie en mode coop (2 joueurs, pierres magiques)
 *
 * L'agent (X) doit atteindre le drapeau pendant que le soutien (Y) maintient
 * les pierres '@' enfoncees pour ouvrir les portes 'D'. Le texte de lore
 * data/textes/lore_coop.txt est affiche avant le niveau data/yaml/coop.yaml.
 * Les deux joueurs partagent un pool de vies (kViesCoop).
 */
void lancerPartieCoop();

#endif // JEU_H
