#ifndef MENUS_H
#define MENUS_H

#include <string>
#include <vector>

/**
 * @brief Affiche un cadre de menu avec le choix selectionne en cyan
 * @param titre Titre centre en haut du cadre
 * @param items Liste des choix proposes
 * @param selection Index du choix surligne
 */
void afficherCadre(const std::string & titre,
                   const std::vector<std::string> & items,
                   unsigned selection);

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

#endif // MENUS_H
