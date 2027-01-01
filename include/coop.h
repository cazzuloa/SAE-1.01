#ifndef COOP_H
#define COOP_H

/**
 * @brief Lance une partie en mode coop (2 joueurs, pierres magiques)
 *
 * L'agent (X) doit atteindre le drapeau pendant que le soutien (Y) maintient
 * les pierres '@' enfoncees pour ouvrir les portes 'D'. Le texte de lore
 * data/textes/lore_coop.txt est affiche avant le niveau data/yaml/coop.yaml.
 * Les deux joueurs partagent un pool de vies (kViesCoop).
 */
void lancerPartieCoop();

#endif // COOP_H
