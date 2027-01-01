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
 * @brief Vide le buffer clavier avant une saisie avec getline
 */
void viderEntree();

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
 * @brief Vrai si le pseudo est utilisable : ni vide, ni avec des espaces
 */
bool pseudoValide(const std::string & pseudo);

/**
 * @brief Demande un pseudo valide au debut de la partie
 */
std::string demanderPseudo();

/**
 * @brief Calcule les points d'un niveau (issue 31, calcul en entiers)
 *
 * base       = casesLibres * kPointsParCase
 * efficacite = coupsOptimaux / coups (en pourcentage)
 * partieBase = base * (kBaseEfficacite + efficacite/2) / kPourcent
 * malusVies  = viesPerdues * (base / kPointsParCase)
 * bonusItems = items * kPointsParBonus (+ kBonusTousRamasses si tout pris)
 */
unsigned calculerScore(unsigned casesLibres, int coupsOptimaux,
                       unsigned coups, unsigned viesPerdues,
                       unsigned items, unsigned nbBonus);

/**
 * @brief Ramasse une etoile bonus eventuelle sur la case du joueur
 */
unsigned ramasserBonus(matrice2D & mat, const position & pos,
                       const parametres & params);

/**
 * @brief Teleporte le joueur s'il vient d'arriver sur une case 'T'
 *
 * Le deplacement vers l'autre 'T' ne declenche pas de nouvelle teleportation.
 */
void appliquerTeleporteur(matrice2D & mat, position & pos,
                          const teleporteurs & tele,
                          const parametres & params);

/**
 * @brief Retire une vie au joueur et le replace sur une case libre proche
 *        de sa case de depart
 */
void perdreVie(matrice2D & mat, position & posJoueur,
               const position & posDepart, unsigned & nbVies,
               const parametres & params);

/**
 * @brief Enregistre le score du joueur et affiche le classement (exo5)
 */
void finDePartie(const score & nouveau, const std::string & nomNiveau,
                 const std::string & pseudo);

/**
 * @brief Boucle de jeu commune aux deux modes (aléatoire / fichier)
 * @param mat Grille de jeu (modifiée)
 * @param posJoueur Position du joueur (modifiée)
 * @param posDrapeau Position du drapeau
 * @param params Paramètres de jeu
 * @param nomNiveau Nom affiché du niveau
 * @param pseudo Pseudo du joueur
 * @param nbBonus Nombre d'etoiles bonus presentes dans la grille
 * @param tele Positions des deux téléporteurs 'T'
 * @param nbViesDepart Vies au debut du niveau
 * @param nbViesRestantes Vies restantes apres le niveau (sortie)
 * @param pointsNiveau Points obtenus sur ce niveau (sortie)
 * @param enregistrer Faut-il enregistrer le score dans le classement
 * @return true si le niveau est gagne, false si le joueur n'a plus de vies
 */
bool boucleJeu(matrice2D & mat, position & posJoueur,
               const position & posDrapeau, const parametres & params,
               const std::string & nomNiveau, const std::string & pseudo,
               unsigned nbBonus, const teleporteurs & tele,
               unsigned nbViesDepart, unsigned & nbViesRestantes,
               unsigned & pointsNiveau, bool enregistrer = true);

#endif // JEU_H
