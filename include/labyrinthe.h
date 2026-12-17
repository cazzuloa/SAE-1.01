#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include "type.h"

#include <string>

/**
 * @brief Charge un niveau depuis un fichier YAML
 *
 * Format attendu (voir data/yaml/niveau1.yaml) :
 *   nbLignes: 7
 *   nbColonnes: 11
 *   joueur:
 *     ordonnee: 1
 *     abscisse: 1
 *   drapeau:
 *     ordonnee: 5
 *     abscisse: 9
 *   grille:
 *     ###########
 *     #   #     #
 *     ...
 *
 * @param nomFichier Nom du fichier YAML à lire
 * @param mat Grille remplie (sortie)
 * @param posJoueur Position du joueur (sortie)
 * @param posDrapeau Position du drapeau (sortie)
 * @param params Paramètres de jeu (symboles personnalisés)
 * @return true si le fichier est valide, false sinon
 */
bool initJeuFichier (const std::string & nomFichier,
                     matrice2D & mat,
                     position & posJoueur,
                     position & posDrapeau,
                     const parametres & params);

void initLabyFixe(matrice2D & mat);

/**
 * @brief Vérifie qu'une case se trouve à l'intérieur du labyrinthe
 * @param ord Ordonnée de la case à tester
 * @param abs Abscisse de la case à tester
 * @param nbLignes Nombre de lignes du labyrinthe
 * @param nbColonnes Nombre de colonnes du labyrinthe
 * @return true si la case est intérieure (hors des murs de bordure)
 */
bool estValide(int ord, int abs, unsigned nbLignes, unsigned nbColonnes);

/**
 * @brief genererLabyrinthe
 * @param mat
 * @param nbligne
 * @param nbColumn
 * @param posJoueur
 * @param posDrapeau
 * @param params Paramètres de jeu (symboles personnalisés)
 */
void genererLabyrinthe(matrice2D & mat, unsigned nbligne, unsigned nbColumn,
                        position & posJoueur, position & posDrapeau,
                        const parametres & params);

#endif // LABYRINTHE_H
