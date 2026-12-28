#ifndef SCORES_H
#define SCORES_H

#include "type.h"

#include <string>
#include <vector>

/**
 * @brief Charge les scores depuis un fichier YAML
 *
 * Format attendu :
 *   scores:
 *     - pseudo: Alice
 *       points: 660
 *       nbCoups: 25
 *       nbOptimaux: 20
 *       niveau: niveau1.yaml
 *
 * @param nomFichier Nom du fichier à lire
 * @return Vecteur des scores (vide si le fichier n'existe pas)
 */
std::vector<score> chargerScores (const std::string & nomFichier);

/**
 * @brief Ajoute un score, trie par points decroissants et garde les 10 meilleurs
 * @param listeScores Classement à mettre à jour
 * @param nouveauScore Score à ajouter
 */
void ajouterScore (std::vector<score> & listeScores,
                   const score & nouveauScore);

/**
 * @brief Sauvegarde le classement au format YAML
 * @param nomFichier Nom du fichier à écrire
 * @param listeScores Classement à sauvegarder
 * @return true si l'écriture a réussi, false sinon
 */
bool sauvegarderScores (const std::string & nomFichier,
                        const std::vector<score> & listeScores);

#endif // SCORES_H
