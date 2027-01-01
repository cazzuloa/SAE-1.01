#ifndef AFFICHAGE_FTXUI_H
#define AFFICHAGE_FTXUI_H

#include "type.h"
#include "ftxui/dom/elements.hpp"

#include <string>
#include <vector>

/**
 * @brief Affiche un element FTXUI a la taille de l'element (et du terminal)
 */
void renderFtxui(ftxui::Element element);

/**
 * @brief Menu interactif FTXUI
 * @param titre Titre affiche au-dessus du menu
 * @param items Liste des choix
 * @param selection Index selectionne au depart
 * @return Numero du choix (1 a items.size()), 0 si Echap, Ctrl+D ou fin de flux
 */
int menuFtxui(const std::string & titre,
              const std::vector<std::string> & items,
              unsigned selection = 0);

/**
 * @brief Affiche la grille de jeu avec FTXUI
 */
void afficherGrilleFtxui(const matrice2D & mat, const parametres & params,
                         const position & posJoueur = position{0, 0},
                         unsigned rayon = 0);

/**
 * @brief Affiche le HUD solo avec FTXUI
 */
void afficherHudFtxui(unsigned nbCoups, unsigned nbVies, bool aLaCle,
                      bool estNuit);

/**
 * @brief Affiche le HUD du mode coop avec FTXUI
 */
void afficherHudCoopFtxui(unsigned nbCoups, unsigned nbVies,
                          bool portesOuvertes);

/**
 * @brief Affiche un titre et des lignes de texte avec FTXUI
 *
 * Utilise pour la banniere, les regles, le lore, le Top 10 et les messages.
 */
void afficherTexteFtxui(const std::string & titre,
                        const std::vector<std::string> & lignes,
                        bool cadre = true);

#endif // AFFICHAGE_FTXUI_H
