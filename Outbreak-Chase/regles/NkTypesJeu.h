// -----------------------------------------------------------------------------
// FICHIER: regles/NkTypesJeu.h
// DESCRIPTION: Enumerations communes du jeu, telles que fixees par le contrat
//              entre les regles et l'affichage (NkVueMonde, NkEvenements).
// CARACTERISTIQUES:
//   - Les valeurs numeriques sont ecrites dans les fichiers de sauvegarde :
//     on ajoute des valeurs a la fin, on ne reordonne jamais
// AUTEUR: <MOUKEKA SOFO CALEB NATHAN>
// -----------------------------------------------------------------------------

#pragma once

#ifndef __NKJEU_REGLES_NKTYPESJEU_H__
#define __NKJEU_REGLES_NKTYPESJEU_H__

#include "NKCore/NkTypes.h"

namespace jeu
{
	using nkentseu::int32;

	// Camp et mobilite sont deux informations independantes : un enfant peut
	// etre sain et au sol, ou en transition et au sol.
	enum NkCamp : int32
	{
		NK_Camp_Sain = 0,
		NK_Camp_Transition = 1,
		NK_Camp_Virus = 2
	};

	enum NkMobilite : int32
	{
		NK_Mobilite_Normale = 0,
		NK_Mobilite_Essoufflee = 1,
		NK_Mobilite_AuSol = 2
	};

	enum NkEtatManche : int32
	{
		NK_EtatManche_EnAttente = 0,
		NK_EtatManche_EnCours = 1,
		NK_EtatManche_Terminee = 2
	};

	enum NkRaisonFin : int32
	{
		NK_RaisonFin_Aucune = 0,
		NK_RaisonFin_Cloche = 1,
		NK_RaisonFin_ContaminationGenerale = 2
	};
}

#endif // __NKJEU_REGLES_NKTYPESJEU_H__
