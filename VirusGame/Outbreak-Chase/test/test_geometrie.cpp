// -----------------------------------------------------------------------------
// FICHIER: test/test_geometrie.cpp
// DESCRIPTION: Tests console de NkGeometrie (valeurs calculees a la main puis
//              test de propriete sur 10 000 cas aleatoires reproductibles).
// AUTEUR: <MOUKEKA SOFO CALEB NATHAN>
// -----------------------------------------------------------------------------

#include "regles/NkGeometrie.h"
#include "test/NkTestOutils.h"

namespace jeu
{
namespace tests
{
namespace
{
	const NkRectangleAxe OBSTACLE(100.0f, 100.0f, 50.0f, 50.0f);
	const NkRectangleAxe LIMITES(58.0f, 68.0f, 1574.0f, 729.0f);
	const float32 RAYON = 10.0f;

	// Verifie les trois champs d'un resultat en une ligne de test.
	bool Est(const NkResultatCollision &r, float32 dirX, float32 dirY, float32 profondeur)
	{
		return r.chevauche && Proche(dirX, r.direction.x) && Proche(dirY, r.direction.y) && Proche(profondeur, r.profondeur);
	}

	void TestsCercleCercle()
	{
		const NkCercle a(NkVec2f(0.0f, 0.0f), 10.0f);

		// Distance 15 pour une somme de rayons 20 : 5 pixels de recouvrement.
		Verifier(Est(NkGeometrie::CercleContreCercle(a, NkCercle(NkVec2f(15.0f, 0.0f), 10.0f)), -1.0f, 0.0f, 5.0f), "cercles : chevauchement de 5, poussee vers la gauche");

		// Distance exactement egale a la somme des rayons : tangents, pas de contact.
		Verifier(!NkGeometrie::CercleContreCercle(a, NkCercle(NkVec2f(20.0f, 0.0f), 10.0f)).chevauche, "cercles : tangents = pas de contact");

		Verifier(!NkGeometrie::CercleContreCercle(a, NkCercle(NkVec2f(50.0f, 0.0f), 10.0f)).chevauche, "cercles : loin l'un de l'autre");

		// Centres confondus : direction par defaut (0,-1), profondeur = somme des rayons.
		Verifier(Est(NkGeometrie::CercleContreCercle(a, a), 0.0f, -1.0f, 20.0f), "cercles : centres confondus");
	}

	void TestsCercleRectangle()
	{
		// Centre a gauche du rectangle : un seul cote concerne.
		Verifier(Est(NkGeometrie::CercleContreRectangle(NkCercle(NkVec2f(95.0f, 125.0f), RAYON), OBSTACLE), -1.0f, 0.0f, 5.0f), "rectangle : contact par la gauche");

		// Au-dessus : meme logique sur l'autre axe.
		Verifier(Est(NkGeometrie::CercleContreRectangle(NkCercle(NkVec2f(125.0f, 95.0f), RAYON), OBSTACLE), 0.0f, -1.0f, 5.0f), "rectangle : contact par le haut");

		// Pres du coin : le point le plus proche est le coin, la direction est diagonale.
		Verifier(Est(NkGeometrie::CercleContreRectangle(NkCercle(NkVec2f(96.0f, 96.0f), RAYON), OBSTACLE), -0.7071f, -0.7071f, 4.343f), "rectangle : contact par le coin");

		// Distance au rectangle = 10 = rayon : tangent.
		Verifier(!NkGeometrie::CercleContreRectangle(NkCercle(NkVec2f(90.0f, 125.0f), RAYON), OBSTACLE).chevauche, "rectangle : tangent = pas de contact");

		// Centre dans le rectangle : on sort par le cote le plus proche (10 pixels a gauche) + rayon.
		Verifier(Est(NkGeometrie::CercleContreRectangle(NkCercle(NkVec2f(110.0f, 125.0f), RAYON), OBSTACLE), -1.0f, 0.0f, 20.0f), "rectangle : centre a l'interieur, sortie par la gauche");

		// Egalite entre les quatre cotes : l'ordre gauche, droite, haut, bas decide.
		Verifier(Est(NkGeometrie::CercleContreRectangle(NkCercle(NkVec2f(125.0f, 125.0f), RAYON), OBSTACLE), -1.0f, 0.0f, 35.0f), "rectangle : centre exact, egalite -> gauche");
	}

	void TestsLimites()
	{
		Verifier(Est(NkGeometrie::CercleDansLimites(NkCercle(NkVec2f(50.0f, 300.0f), 12.0f), LIMITES), 1.0f, 0.0f, 20.0f), "limites : depasse a gauche");
		Verifier(Est(NkGeometrie::CercleDansLimites(NkCercle(NkVec2f(1630.0f, 300.0f), 12.0f), LIMITES), -1.0f, 0.0f, 10.0f), "limites : depasse a droite");
		Verifier(Est(NkGeometrie::CercleDansLimites(NkCercle(NkVec2f(800.0f, 70.0f), 12.0f), LIMITES), 0.0f, 1.0f, 10.0f), "limites : depasse en haut");
		Verifier(Est(NkGeometrie::CercleDansLimites(NkCercle(NkVec2f(60.0f, 70.0f), 12.0f), LIMITES), 0.7071f, 0.7071f, 14.142f), "limites : depasse dans un coin");
		Verifier(!NkGeometrie::CercleDansLimites(NkCercle(NkVec2f(800.0f, 400.0f), 12.0f), LIMITES).chevauche, "limites : deja a l'interieur");
	}

	// Test de propriete : au lieu de predire chaque resultat, on affirme une regle
	// qui doit toujours etre vraie, puis on l'essaie sur 10 000 positions tirees
	// au hasard. Le generateur est initialise avec une graine fixe : le test
	// donne le meme resultat a chaque execution et sur chaque machine.
	void TestPropriete()
	{
		nkentseu::math::NkLcg32 hasard(12345u);
		int32 contacts = 0;
		int32 restes = 0;

		for (int32 i = 0; i < 10000; ++i)
		{
			const NkCercle cercle(NkVec2f(hasard.NextFloat32(60.0f, 190.0f), hasard.NextFloat32(60.0f, 190.0f)), hasard.NextFloat32(2.0f, 20.0f));
			const NkResultatCollision avant = NkGeometrie::CercleContreRectangle(cercle, OBSTACLE);

			if (!avant.chevauche)
			{
				continue;
			}

			++contacts;
			const NkCercle deplace(NkGeometrie::PositionCorrigee(cercle, avant), cercle.rayon);

			if (NkGeometrie::CercleContreRectangle(deplace, OBSTACLE).chevauche)
			{
				++restes;
			}
		}

		// Si aucun cas n'avait touche l'obstacle, le test ne prouverait rien.
		Verifier(contacts > 1000, "propriete : assez de cas en contact pour etre significatif");
		Verifier(restes == 0, "propriete : apres repoussement, plus aucun contact");
	}
}

	void ExecuterTestsGeometrie()
	{
		std::printf("-- Geometrie --\n");
		TestsCercleCercle();
		TestsCercleRectangle();
		TestsLimites();
		TestPropriete();
	}
}
}
