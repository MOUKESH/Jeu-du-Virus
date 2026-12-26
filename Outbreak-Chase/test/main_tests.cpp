// -----------------------------------------------------------------------------
// FICHIER: test/main_tests.cpp
// DESCRIPTION: Point d'entree unique des tests console : lance chaque famille
//              de tests puis rend 0 si tout passe, 1 sinon.
// AUTEUR: <MOUKEKA SOFO CALEB NATHAN>
// -----------------------------------------------------------------------------

#include <cstdio>

#include "test/NkTestOutils.h"

int main()
{
	std::printf("==== Tests des regles ====\n");
	jeu::tests::ExecuterTestsGeometrie();
	jeu::tests::ExecuterTestsSauvegarde();
	std::printf("==== %d verifications, %d echec(s) ====\n", jeu::tests::gNumero, jeu::tests::gEchecs);

	// Le script qui lance tous les tests ne lit que ce code de sortie.
	return jeu::tests::gEchecs == 0 ? 0 : 1;
}
