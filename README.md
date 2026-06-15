# Geometry Modeling - TP1 Half-Edge Mesh Viewer

Projet réalisé dans le cadre du cours de Geometry Modeling à l'ESIEE Paris.

Visualiseur de maillages 3D basé sur la structure de données half-edge, avec
plusieurs opérations géométriques implémentées (chargement OBJ, calcul de
normales, silhouette, triangulation, surface de révolution, simplification).

## Fonctionnalités implémentées

- **readFile** : lecture de fichiers `.obj` et construction de la structure
  half-edge en mémoire (avec résolution des twins via twin_map)
- **computeNormals** :
  - normale des faces via la formule de Newell (robuste sur les faces concaves)
  - normale des sommets par moyenne des normales des faces voisines
- **Silhouette** : détection des arêtes de contour via produit scalaire
  `normale · vecteur_caméra` (condition `dot1 * dot2 < 0`)
- **Triangulation** : ear clipping avec gestion des polygones concaves
  (3 conditions : convexité, point dans le triangle, dans le polygone)
- **Surface of Revolution** : génération d'objets 3D à partir d'un profil 2D
  (vase, champignon, etc.)
- **Tests de cohérence** : `checkMesh()` vérifie la validité de la structure
  half-edge après chaque opération

## Technologies

- **C++** avec Visual Studio
- **OpenGL** (GLEW + freeglut) pour le rendu
- **GLM** pour les transformations matricielles
- **NFD** (Native File Dialog) pour le chargement de fichiers

## Structure du code
myMesh.h / myMesh.cpp       → classe principale du maillage
myHalfedge.h / myHalfedge.cpp → demi-arêtes (source, twin, next, prev, face)
myFace.h / myFace.cpp        → faces du maillage
myVertex.h / myVertex.cpp    → sommets (point 3D, originof, normale)
myPoint3D / myVector3D       → structures géométriques de base
main.cpp                     → interface OpenGL et menu

## Compilation et lancement

1. Ouvrir `myproj.sln` dans Visual Studio
2. Sélectionner la configuration **Debug**
3. Compiler avec `Ctrl + Shift + B`
4. Lancer avec `F5`

Le dauphin (`dolphin.obj`) est chargé par défaut. Clic droit sur la fenêtre
pour accéder au menu des opérations.

## Résultats

Sur le mesh du dauphin :
- 102 vertices, 404 half-edges, 108 faces
- Triangulation : conservation correcte de la structure
- Silhouette et normales fonctionnelles

Sur le mesh d'engrenage (faces concaves à 32 sommets) :
- Triangulation par ear clipping correcte
- Normales calculées avec Newell pour gérer les faces non-convexes

## Auteur

Nikola - ESIEE Paris
