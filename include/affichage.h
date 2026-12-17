#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "type.h"
#include <iostream>
#include <map>
#include <string>

/**
 * @brief Permet d'effacer l'écran
 */
void clearScreen ();

/**
 * @brief Change la couleur du texte (codes VT100)
 * @param coul Code de couleur VT100 (voir constantes.h)
 * @note Prog10, ex 1
 */
void couleur (const unsigned & coul);

/**
 * @brief Affiche une matrice 2D (la grille de jeu) dans le terminal
 * @param mat La grille à afficher
 * @param params Les paramètres de jeu (symboles et couleurs personnalisés)
 * @note Prog10, ex2 / Prog13, ex3
 */
void afficheMatrice2D(const matrice2D & mat, const parametres & params);

/**
 * @brief Affiche une chaîne de caractères dans une couleur donnée
 * @param coul Code de couleur VT100
 * @param str Texte à afficher
 */
void afficherTexteCouleur(const unsigned & coul, const std::string & str);

/**
 * @brief Affiche toutes les paires cle : valeur d'une map (fonction générique)
 *
 * Les clés apparaissent dans l'ordre alphabétique car std::map maintient
 * ses éléments triés selon la clé.
 *
 * @param maMap La map à afficher (non modifiée)
 */
template <typename T, typename U>
void afficheMap (const std::map<T, U> & maMap)
{
    for (const std::pair<const T, U> & paire : maMap) {
        std::cout << paire.first << " : " << paire.second << std::endl;
    }
}

/**
 * @brief Affiche le classement des meilleurs scores (Top 10)
 *
 * Le premier est affiché en jaune/or, les suivants en blanc.
 *
 * @param listeScores Vecteur de scores (déjà trié par nbCoups croissant)
 */
void afficherTop10 (const std::vector<score> & listeScores);

/**
 * @brief Affiche le HUD : nombre de coups, vies restantes et cle
 * @param nbCoups Nombre de deplacements deja effectues
 * @param nbVies Nombre de vies restantes
 * @param aLaCle Vrai si le joueur possede la cle
 */
void afficherHUD(unsigned nbCoups, unsigned nbVies, bool aLaCle);

/**
 * @brief Affiche le HUD du mode coop : coups, vies partagees et portes
 * @param nbCoups Nombre total de deplacements des deux joueurs
 * @param nbVies Vies restantes du pool partage
 * @param portesOuvertes Etat courant des portes
 * @param aLaCle Vrai si l'equipe possede la cle
 */
void afficherHUDCoop(unsigned nbCoups, unsigned nbVies,
                     bool portesOuvertes, bool aLaCle);

/**
 * @brief Affiche les regles du jeu depuis le menu principal
 */
void afficherRegles();

/**
 * @brief afficherBanner
 */
void afficherBanner();

/**
 * @brief Affiche un texte de lore, une pause toutes les 3 phrases.
 * @param nomFichier Nom du fichier texte à lire
 */
void afficherLore(const std::string & nomFichier);

/**
 * @brief afficherMenuJouer
 */
void afficherMenuJouer();

#endif // AFFICHAGE_H
