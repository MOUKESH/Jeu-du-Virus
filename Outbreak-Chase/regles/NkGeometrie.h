// -----------------------------------------------------------------------------
// FICHIER: Regles/NkGeometrie.h
// DESCRIPTION: Formes et tests de collision 2D de la cour d'ecole (cercle contre
//              cercle, cercle contre rectangle, cercle garde dans des limites).
//              Ce fichier sert de modele aux autres fichiers de regles.
// CARACTERISTIQUES:
//   - Aucune dependance a l'affichage : seulement NKCore et NKMath de Nkentseu
//   - Fonctions pures : meme entree, meme sortie, ce qui les rend faciles a tester
//   - Convention de resultat : la direction va de l'obstacle vers l'enfant
// ALGORITHMES IMPLEMENTES:
//   - Cercle/cercle par comparaison des distances au carre
//   - Cercle/rectangle par recherche du point du rectangle le plus proche
//   - Cercle dans des limites par ecretage du centre
// AUTEUR: <MOUKEKA SOFO CALEB NATHAN>
// -----------------------------------------------------------------------------

#pragma once

#ifndef __NKJEU_REGLES_NKGEOMETRIE_H__
#define __NKJEU_REGLES_NKGEOMETRIE_H__

#include "NKCore/NkTypes.h"
#include "NKMath/NKMath.h"

namespace jeu
{
	using nkentseu::float32;
	using nkentseu::int32;
	using nkentseu::math::NkVec2f;

	// Un enfant est un cercle pose a ses pieds : une vue de dessus n'a pas besoin de plus.
	struct NkCercle
	{
		NkVec2f centre;
		float32 rayon;

		NkCercle()
			: centre(0.0f, 0.0f)
			, rayon(0.0f)
		{
		}

		NkCercle(const NkVec2f &c, float32 r)
			: centre(c)
			, rayon(r)
		{
		}
	};

	// Les murs, bancs et la voiture sont des rectangles non tournes : le calcul reste simple.
	struct NkRectangleAxe
	{
		float32 x;
		float32 y;
		float32 largeur;
		float32 hauteur;

		NkRectangleAxe()
			: x(0.0f)
			, y(0.0f)
			, largeur(0.0f)
			, hauteur(0.0f)
		{
		}

		NkRectangleAxe(float32 px, float32 py, float32 l, float32 h)
			: x(px)
			, y(py)
			, largeur(l)
			, hauteur(h)
		{
		}
	};

	// Une seule structure de reponse pour toutes les fonctions : l'appelant
	// n'a qu'une facon de lire le resultat.
	struct NkResultatCollision
	{
		bool chevauche;       // false : aucun contact, les deux autres champs sont a zero
		NkVec2f direction;    // vecteur unitaire, de l'obstacle vers l'enfant
		float32 profondeur;   // distance a parcourir dans cette direction pour sortir

		NkResultatCollision()
			: chevauche(false)
			, direction(0.0f, 0.0f)
			, profondeur(0.0f)
		{
		}
	};

	class NkGeometrie
	{
	public:
		// Petit surplus ajoute au repoussement : sans lui, l'enfant resterait
		// exactement tangent et le test de l'image suivante le declarerait
		// en contact par erreur d'arrondi.
		static constexpr float32 MARGE_REPOUSSEMENT = 0.001f;

		// Direction choisie quand les deux centres sont confondus : n'importe laquelle
		// convient, mais elle doit etre fixe pour que le jeu reste reproductible.
		static NkVec2f DirectionParDefaut();

		// a est l'enfant, b l'obstacle : la direction va de b vers a.
		static NkResultatCollision CercleContreCercle(const NkCercle &a, const NkCercle &b);

		// Le rectangle est l'obstacle : la direction va du rectangle vers le cercle.
		static NkResultatCollision CercleContreRectangle(const NkCercle &cercle, const NkRectangleAxe &rect);

		// Inverse des deux precedentes : le cercle doit rester DANS les limites.
		// La direction indique alors de quel cote le ramener vers l'interieur.
		static NkResultatCollision CercleDansLimites(const NkCercle &cercle, const NkRectangleAxe &limites);

		// Nouveau centre apres application du repoussement. Ne modifie pas le cercle d'origine.
		static NkVec2f PositionCorrigee(const NkCercle &cercle, const NkResultatCollision &resultat);
	};
}

#endif // __NKJEU_REGLES_NKGEOMETRIE_H__
