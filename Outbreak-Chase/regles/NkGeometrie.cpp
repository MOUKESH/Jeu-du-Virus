// -----------------------------------------------------------------------------
// FICHIER: Regles/NkGeometrie.cpp
// DESCRIPTION: Implementation des collisions 2D declarees dans NkGeometrie.h.
// AUTEUR: <MOUKEKA SOFO CALEB NATHAN>
// -----------------------------------------------------------------------------

#include "regles/NkGeometrie.h"

namespace jeu
{
	using nkentseu::math::NkClamp;
	using nkentseu::math::NkSqrt;

	NkVec2f NkGeometrie::DirectionParDefaut()
	{
		// Vers le haut de l'ecran (y vers le bas) : choix arbitraire mais stable.
		return NkVec2f(0.0f, -1.0f);
	}

	NkResultatCollision NkGeometrie::CercleContreCercle(const NkCercle &a, const NkCercle &b)
	{
		NkResultatCollision resultat;
		const NkVec2f ecart = a.centre - b.centre;
		const float32 sommeRayons = a.rayon + b.rayon;
		const float32 distanceCarree = ecart.x * ecart.x + ecart.y * ecart.y;

		// On compare des carres pour eviter une racine carree dans le cas le plus frequent : pas de contact.
		// L'egalite est exclue : deux cercles tangents ne se genent pas.
		if (distanceCarree >= sommeRayons * sommeRayons)
		{
			return resultat;
		}

		resultat.chevauche = true;

		// Centres confondus : la division par la distance donnerait un resultat indefini.
		if (distanceCarree <= 0.0f)
		{
			resultat.direction = DirectionParDefaut();
			resultat.profondeur = sommeRayons;
			return resultat;
		}

		const float32 distance = NkSqrt(distanceCarree);
		resultat.direction = NkVec2f(ecart.x / distance, ecart.y / distance);
		resultat.profondeur = sommeRayons - distance;
		return resultat;
	}

	NkResultatCollision NkGeometrie::CercleContreRectangle(const NkCercle &cercle, const NkRectangleAxe &rect)
	{
		NkResultatCollision resultat;
		const float32 gauche = rect.x;
		const float32 droite = rect.x + rect.largeur;
		const float32 haut = rect.y;
		const float32 bas = rect.y + rect.hauteur;

		// Le point du rectangle le plus proche du centre : si le cercle touche le
		// rectangle, c'est forcement par ce point.
		const float32 procheX = NkClamp(cercle.centre.x, gauche, droite);
		const float32 procheY = NkClamp(cercle.centre.y, haut, bas);
		const float32 ecartX = cercle.centre.x - procheX;
		const float32 ecartY = cercle.centre.y - procheY;
		const float32 distanceCarree = ecartX * ecartX + ecartY * ecartY;

		if (distanceCarree > 0.0f)
		{
			// Centre a l'exterieur : cas normal d'un enfant qui frole un obstacle.
			if (distanceCarree >= cercle.rayon * cercle.rayon)
			{
				return resultat;
			}

			const float32 distance = NkSqrt(distanceCarree);
			resultat.chevauche = true;
			resultat.direction = NkVec2f(ecartX / distance, ecartY / distance);
			resultat.profondeur = cercle.rayon - distance;
			return resultat;
		}

		// Centre a l'interieur (ou sur le bord) : le point le plus proche est le centre
		// lui-meme, donc il n'y a pas de direction a deduire. On sort par le cote le plus
		// proche. A egalite l'ordre gauche, droite, haut, bas garde le resultat deterministe.
		const float32 versGauche = cercle.centre.x - gauche;
		const float32 versDroite = droite - cercle.centre.x;
		const float32 versHaut = cercle.centre.y - haut;
		const float32 versBas = bas - cercle.centre.y;

		float32 meilleure = versGauche;
		NkVec2f direction(-1.0f, 0.0f);

		if (versDroite < meilleure)
		{
			meilleure = versDroite;
			direction = NkVec2f(1.0f, 0.0f);
		}

		if (versHaut < meilleure)
		{
			meilleure = versHaut;
			direction = NkVec2f(0.0f, -1.0f);
		}

		if (versBas < meilleure)
		{
			meilleure = versBas;
			direction = NkVec2f(0.0f, 1.0f);
		}

		// Il faut franchir le bord puis encore un rayon pour que le cercle entier soit dehors.
		resultat.chevauche = true;
		resultat.direction = direction;
		resultat.profondeur = meilleure + cercle.rayon;
		return resultat;
	}

	NkResultatCollision NkGeometrie::CercleDansLimites(const NkCercle &cercle, const NkRectangleAxe &limites)
	{
		NkResultatCollision resultat;

		// Le cercle est entierement dedans quand son centre reste dans le rectangle
		// reduit d'un rayon de chaque cote.
		const float32 minX = limites.x + cercle.rayon;
		const float32 maxX = limites.x + limites.largeur - cercle.rayon;
		const float32 minY = limites.y + cercle.rayon;
		const float32 maxY = limites.y + limites.hauteur - cercle.rayon;

		const float32 cibleX = NkClamp(cercle.centre.x, minX, maxX);
		const float32 cibleY = NkClamp(cercle.centre.y, minY, maxY);
		const float32 pousseeX = cibleX - cercle.centre.x;
		const float32 pousseeY = cibleY - cercle.centre.y;
		const float32 distanceCarree = pousseeX * pousseeX + pousseeY * pousseeY;

		if (distanceCarree <= 0.0f)
		{
			return resultat;
		}

		const float32 distance = NkSqrt(distanceCarree);
		resultat.chevauche = true;
		resultat.direction = NkVec2f(pousseeX / distance, pousseeY / distance);
		resultat.profondeur = distance;
		return resultat;
	}

	NkVec2f NkGeometrie::PositionCorrigee(const NkCercle &cercle, const NkResultatCollision &resultat)
	{
		if (!resultat.chevauche)
		{
			return cercle.centre;
		}

		const float32 pas = resultat.profondeur + MARGE_REPOUSSEMENT;
		return NkVec2f(cercle.centre.x + resultat.direction.x * pas, cercle.centre.y + resultat.direction.y * pas);
	}
}
