# Provenance de FTXUI

Bibliothèque tierce vendorée dans `external/ftxui/` (issue #1).

- **Nom** : FTXUI — C++ Functional Terminal User Interface
- **Auteur** : Arthur Sonzogni
- **Dépôt** : https://github.com/ArthurSonzogni/FTXUI
- **Version** : tag `v7.0.3` (commit `f921fad208912747c17d129a8ef75ec7624b6eec`, 2026-08-06)
- **Licence** : MIT (voir `LICENSE`)
- **Date d'intégration** : 2027-01-01

## Contenu copié

- `include/` : en-têtes publics (`ftxui/component`, `ftxui/dom`, `ftxui/screen`, `ftxui/util`)
- `src/ftxui/` : 76 fichiers `.cpp`, liste exacte des bibliothèques `screen`, `dom` et `component` du `CMakeLists.txt` amont (les `*_test.cpp`, `*_fuzzer.cpp`, `loop.cpp` non compilé en v7.0.3, modules `*.cppm` et fichiers de build sont exclus)
- `LICENSE`
- `ftxui.pri` : `INCLUDEPATH` (`include/` et `src/` pour les en-têtes privés) et liste des sources à inclure depuis `CTF.pro` (`include(external/ftxui/ftxui.pri)`)

Aucune modification du code source de FTXUI.
