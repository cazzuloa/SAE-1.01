#include "scores.h"

#include <algorithm>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

/**
 * @brief Extrait la valeur (après "cle:") d'une ligne YAML.
 */
static string valeurApresDeuxPoints(const string & ligne) {
    size_t pos = ligne.find(':');
    if (pos == string::npos) return "";
    size_t i = pos + 1;
    while (i < ligne.size() && ligne[i] == ' ') ++i;
    return ligne.substr(i);
}

/**
 * @brief Charge les scores depuis un fichier YAML (voir scores.h).
 */
vector<score> chargerScores (const string & nomFichier) {
    vector<score> liste;
    ifstream ifs(cheminYaml(nomFichier));
    if (!ifs.is_open()) return liste;  // fichier absent : vecteur vide

    string ligneCourante;
    score courant;
    bool enCours = false;

    while (getline(ifs, ligneCourante)) {
        size_t tiret = ligneCourante.find("- pseudo:");
        if (tiret != string::npos) {
            if (enCours && !courant.pseudo.empty()) liste.push_back(courant);
            courant = score();
            courant.pseudo = valeurApresDeuxPoints(ligneCourante.substr(tiret + 1));
            if (courant.pseudo.empty() ||
                courant.pseudo.find(' ') != string::npos)
                courant.pseudo.clear();
            enCours = true;
        }
        else if (enCours && ligneCourante.find("points:") != string::npos) {
            if (courant.pseudo.empty()) continue;
            string v = valeurApresDeuxPoints(ligneCourante);
            courant.points = lireEntier(v, 0);
        }
        else if (enCours && ligneCourante.find("nbCoups:") != string::npos) {
            if (courant.pseudo.empty()) continue;
            string v = valeurApresDeuxPoints(ligneCourante);
            courant.nbCoups = lireEntier(v, 0);
        }
        else if (enCours && ligneCourante.find("nbOptimaux:") != string::npos) {
            if (courant.pseudo.empty()) continue;
            string v = valeurApresDeuxPoints(ligneCourante);
            courant.nbOptimaux = lireEntier(v, 0);
        }
        else if (enCours && ligneCourante.find("niveau:") != string::npos) {
            if (courant.pseudo.empty()) continue;
            courant.niveau = valeurApresDeuxPoints(ligneCourante);
        }
    }
    if (enCours && !courant.pseudo.empty()) liste.push_back(courant);

    return liste;
}

/**
 * @brief Ajoute un score, trie et garde les 10 meilleurs (voir scores.h).
 */
void ajouterScore (vector<score> & listeScores, const score & nouveauScore) {
    listeScores.push_back(nouveauScore);
    sort(listeScores.begin(), listeScores.end(),
         [](const score & a, const score & b) {
             return a.points > b.points;
         });
    if (listeScores.size() > kTailleTop10)
        listeScores.resize(kTailleTop10);
}

/**
 * @brief Sauvegarde le classement au format YAML (voir scores.h).
 */
bool sauvegarderScores (const string & nomFichier,
                        const vector<score> & listeScores) {
    ofstream ofs(cheminYaml(nomFichier));
    if (!ofs.is_open()) return false;

    ofs << "scores:" << endl;
    for (const score & s : listeScores) {
        ofs << "  - pseudo: " << s.pseudo << endl;
        ofs << "    points: " << s.points << endl;
        ofs << "    nbCoups: " << s.nbCoups << endl;
        ofs << "    nbOptimaux: " << s.nbOptimaux << endl;
        ofs << "    niveau: " << s.niveau << endl;
    }
    return true;
}
