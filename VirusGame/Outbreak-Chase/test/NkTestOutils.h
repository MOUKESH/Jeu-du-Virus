// -----------------------------------------------------------------------------
// FICHIER: test/NkTestOutils.h
// DESCRIPTION: Outils communs a tous les tests console : verification numerotee,
//              comparaison avec tolerance, compteurs partages.
// AUTEUR: <MOUKEKA SOFO CALEB NATHAN>
// -----------------------------------------------------------------------------

#pragma once

#ifndef __NKJEU_TEST_NKTESTOUTILS_H__
#define __NKJEU_TEST_NKTESTOUTILS_H__

#include <cstdio>
#include <cmath>

#include "NKCore/NkTypes.h"

namespace jeu
{
	namespace tests
	{
		using nkentseu::float32;
		using nkentseu::int32;

		// Compteurs partages par tous les fichiers de test : la numerotation continue
		// d'un fichier a l'autre et main() lit le total d'echecs a la fin.
		inline int32 gNumero = 0;
		inline int32 gEchecs = 0;

		inline void Verifier(bool condition, const char *description)
		{
			++gNumero;

			if (condition)
			{
				std::printf("[%03d] OK     %s\n", gNumero, description);
				return;
			}

			++gEchecs;
			std::printf("[%03d] ECHEC  %s\n", gNumero, description);
		}

		// Deux nombres a virgule ne sont jamais egaux a l'octet pres apres un calcul :
		// on les compare avec une tolerance.
		inline bool Proche(float32 attendu, float32 obtenu, float32 tolerance = 0.001f)
		{
			return std::fabs(attendu - obtenu) <= tolerance;
		}

		// Chaque fichier de test expose une fonction, appelee par main_tests.cpp.
		void ExecuterTestsGeometrie();
		void ExecuterTestsSauvegarde();
	}
}

#endif // __NKJEU_TEST_NKTESTOUTILS_H__
