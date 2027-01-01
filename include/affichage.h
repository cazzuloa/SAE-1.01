#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "type.h"
#include <iostream>
#include <map>
#include <string>
#include <vector>

/**
 * @brief Mode d'affichage choisi au demarrage : 0 = Classique (ANSI), 1 = FTXUI
 */
extern int gModeAffichage;

/**
 * @brief Affiche la grille de jeu avec FTXUI (mode 1)
 *
 * @param mat La grille a afficher
 * @param params Les parametres de jeu (symboles et couleurs personnalises)
 * @param posJoueur Position du joueur (centre du brouillard)
 * @param rayon Distance de vision (0 = tout visible)
 */
void afficherGrilleFtxui(const matrice2D & mat, const parametres & params,
                         const position & posJoueur = position{0, 0},
                         unsigned rayon = 0);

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
 * @param posJoueur Position du joueur (centre du brouillard)
 * @param rayon Distance de vision (0 = tout visible)
 * @note Prog10, ex2 / Prog13, ex3
 */
void afficheMatrice2D(const matrice2D & mat, const parametres & params,
                      const position & posJoueur = position{0, 0},
                      unsigned rayon = 0);

/**
 * @brief Affiche une chaîne de caractères dans une couleur donnée
 * @param coul Code de couleur VT100
 * @param str Texte à afficher
 */
void afficherTexteCouleur(const unsigned & coul, const std::string & str);

/**
 * @brief Affiche le classement des meilleurs scores (Top 10)
 *
 * Le premier est affiché en jaune/or, les suivants en blanc.
 *
 * @param listeScores Vecteur de scores (déjà trié par points décroissants)
 */
void afficherTop10 (const std::vector<score> & listeScores);

/**
 * @brief Affiche le HUD : nombre de coups, vies restantes et cle
 * @param nbCoups Nombre de deplacements deja effectues
 * @param nbVies Nombre de vies restantes
 * @param aLaCle Vrai si le joueur possede la cle
 * @param estNuit Vrai si la nuit est tombee (brouillard reduit)
 */
void afficherHUD(unsigned nbCoups, unsigned nbVies, bool aLaCle,
                 bool estNuit = false);

/**
 * @brief Affiche le HUD du mode coop : coups, vies partagees et portes
 * @param nbCoups Nombre total de deplacements des deux joueurs
 * @param nbVies Vies restantes du pool partage
 * @param portesOuvertes Etat courant des portes
 */
void afficherHUDCoop(unsigned nbCoups, unsigned nbVies,
                     bool portesOuvertes);

/**
 * @brief Affiche une pause simple : une touche pour continuer
 */
void attendreEntree();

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
 * @brief Affiche le menu principal et renvoie le choix (0 = quitter)
 * @return 1 pour Jouer, 2 pour les regles, 3 pour le Top 10, 4 pour Quitter
 */
int afficherMenuPrincipal();

/**
 * @brief Affiche le sous-menu "Jouer" et renvoie le choix (0 = retour)
 * @return 1 a 5 selon le mode choisi
 */
int afficherMenuJouer();

/**
 * @brief Affiche un cadre de menu avec le choix selectionne en cyan
 * @param titre Titre centre en haut du cadre
 * @param items Liste des choix proposes
 * @param selection Index du choix surligne
 */
void afficherCadre(const std::string & titre,
                   const std::vector<std::string> & items,
                   unsigned selection);

#endif // AFFICHAGE_H
