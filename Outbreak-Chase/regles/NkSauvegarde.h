// -----------------------------------------------------------------------------
// FICHIER: regles/NkSauvegarde.h
// DESCRIPTION: Enregistrement d'une partie dans un fichier et relecture.
// CARACTERISTIQUES:
//   - Format binaire : les flottants sont recopies tels quels, donc la
//     relecture redonne exactement les memes valeurs (aucun arrondi)
//   - Un fichier abime, tronque ou incoherent est refuse sans toucher a l'etat
//   - Meme machine et meme compilateur supposes (octets ecrits dans l'ordre natif)
// FORMAT (chaque nombre fait 4 octets) :
//   0  : marque 0x4E4B5653 ("NKVS")
//   4  : version du format (1)
//   8  : nombre d'enfants
//   12 : les enfants, 64 octets chacun (13 champs, dans l'ordre de NkEtatEnfant)
//   puis : pas courant, manche, nombre de manches, etat, raison de fin,
//          pas restants, duree, virus de depart, nombre de joueurs,
//          les deux scores, partie terminee, vainqueur
// AUTEUR: <MOUKEKA SOFO CALEB NATHAN>
// -----------------------------------------------------------------------------

#pragma once

#ifndef __NKJEU_REGLES_NKSAUVEGARDE_H__
#define __NKJEU_REGLES_NKSAUVEGARDE_H__

#include "regles/NkEtatPartie.h"

namespace jeu
{
	class NkSauvegarde
	{
	public:
		// Rend false si le fichier n'a pas pu etre cree ou ecrit en entier.
		static bool Sauvegarder(const NkEtatPartie &etat, const char *chemin);

		// Rend false si le fichier est absent, trop court, d'une autre version
		// ou contient une valeur hors des bornes du contrat. Dans ce cas
		// etat reste exactement comme il etait.
		static bool Charger(const char *chemin, NkEtatPartie &etat);
	};
}

#endif // __NKJEU_REGLES_NKSAUVEGARDE_H__
