#ifndef MODES_H
#define MODES_H

#include <string>

/**
 * @brief Lance une partie complète (labyrinthe aléatoire)
 */
void lancerPartie();

/**
 * @brief Lance une partie depuis un fichier de niveau YAML
 * @param nomFichier Nom du fichier (ex: "niveau1.yaml" ou
 *                   "data/yaml/niveau1.yaml")
 * @param pseudo Pseudo du joueur ; vide si la partie n'a pas encore de pseudo
 * @return true si le niveau a ete gagne, false en cas de defaite ou de
 *         chargement impossible
 */
bool lancerPartieFichier(const std::string & nomFichier,
                         const std::string & pseudo = "");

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
 * @brief Lance le mode Infernale : labyrinthes croissants, vies conservees
 *        et points cumules jusqu'a la defaite
 */
void lancerPartieInfernale();

#endif // MODES_H
