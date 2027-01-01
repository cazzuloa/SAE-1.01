#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#include "type.h"

#include <string>

/**
 * @brief Vérifie qu'une position est dans la grille et n'est pas un mur
 * @param mat Grille du labyrinthe
 * @param p Position a tester
 * @param params Parametres (symbole du mur)
 * @return true si la position est jouable, false sinon
 */
bool estValide(const matrice2D & mat, const position & p,
               const parametres & params);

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
 *
 * @param nomFichier Nom du fichier YAML à lire
 * @param mat Grille remplie (sortie)
 * @param posJoueur Position du joueur (sortie)
 * @param posDrapeau Position du drapeau (sortie)
 * @param params Paramètres de jeu (symboles personnalisés)
 * @param nbBonus Nombre d'etoiles bonus '*' presentes dans la grille (sortie)
 * @param tele Positions des deux téléporteurs 'T' (sortie)
 * @return true si le fichier est valide, false sinon
 */
bool initJeuFichier (const std::string & nomFichier,
                     matrice2D & mat,
                     position & posJoueur,
                     position & posDrapeau,
                     const parametres & params,
                     unsigned & nbBonus,
                     teleporteurs & tele);

/**
 * @brief genererLabyrinthe
 * @param mat
 * @param nbligne
 * @param nbColumn
 * @param posJoueur
 * @param posDrapeau
 * @param params Paramètres de jeu (symboles personnalisés)
 * @param nbBonus Nombre d'etoiles bonus '*' placees dans le labyrinthe (sortie)
 * @param tele Positions des deux téléporteurs 'T' (sortie)
 * @author Gemini (Fournie dans le Sujet)
 */
void genererLabyrinthe(matrice2D & mat, unsigned nbligne, unsigned nbColumn,
                        position & posJoueur, position & posDrapeau,
                        const parametres & params, unsigned & nbBonus,
                        teleporteurs & tele);

/**
 * @brief Charge un niveau coop : contient joueur2 et pierres magiques
 *
 * Format : identique a initJeuFichier(), avec en plus un bloc
 *   joueur2:
 *     ordonnee: 3
 *     abscisse: 1
 * et le caractere '@' autorise dans la grille (pierre magique).
 *
 * @param nomFichier Nom du fichier (ex: "coop.yaml")
 * @param mat Grille remplie (sortie)
 * @param posJ1 Position de l'agent (sortie)
 * @param posJ2 Position du soutien (sortie)
 * @param posDrapeau Position du drapeau (sortie)
 * @param etat Positions des pierres/portes et vies (sortie)
 * @param params Symboles personnalises
 * @param nbBonus Nombre d'etoiles bonus '*' presentes dans la grille (sortie)
 * @param tele Positions des deux téléporteurs 'T' (sortie)
 * @return true si le fichier est valide, false sinon
 */
bool initJeuCoopFichier(const std::string & nomFichier,
                        matrice2D & mat,
                        position & posJ1,
                        position & posJ2,
                        position & posDrapeau,
                        etatCoop & etat,
                        const parametres & params,
                        unsigned & nbBonus,
                        teleporteurs & tele);

#endif // LABYRINTHE_H
