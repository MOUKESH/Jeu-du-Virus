// -----------------------------------------------------------------------------
// FICHIER: regles/NkEtatPartie.h
// DESCRIPTION: Photo complete d'une partie : tout ce qu'il faut pour la
//              sauvegarder, la recharger ou l'envoyer sur le reseau.
// CARACTERISTIQUES:
//   - Memes champs, memes unites et memes bornes que NkVueMonde (contrat)
//   - Tableaux de taille fixe : pas d'allocation, copie par simple affectation
//   - Ne contient que de l'etat, jamais de logique
// AUTEUR: <MOUKEKA SOFO CALEB NATHAN>
// -----------------------------------------------------------------------------

#pragma once

#ifndef __NKJEU_REGLES_NKETATPARTIE_H__
#define __NKJEU_REGLES_NKETATPARTIE_H__

#include "NKCore/NkTypes.h"
#include "NKMath/NKMath.h"
#include "regles/NkTypesJeu.h"

namespace jeu
{
	using nkentseu::float32;
	using nkentseu::math::NkVec2f;

	// Limites du jeu : elles dimensionnent les tableaux et servent a rejeter
	// un fichier de sauvegarde qui annoncerait des nombres impossibles.
	static constexpr int32 NB_ENFANTS_MAX = 10;
	static constexpr int32 NB_JOUEURS_MAX = 2;

	// Valeur de NkEtatPartie::vainqueur tant qu'il n'y en a pas, ou en cas d'egalite.
	static constexpr int32 VAINQUEUR_AUCUN = -1;

	struct NkEtatEnfant
	{
		int32 identifiant;              // de 0 a 9
		bool humain;                    // vrai pour un joueur, faux pour un PNJ
		bool local;                     // vrai pour l'enfant commande sur cette machine
		NkVec2f position;               // les pieds, en pixels de la cour
		NkVec2f positionPrecedente;     // au pas precedent, pour lisser l'affichage
		NkVec2f orientation;            // derniere direction non nulle, de longueur 1
		float32 vitesse;                // pixels par seconde
		NkCamp camp;
		float32 avancementTransition;   // de 0 a 1, et 0 hors transition
		NkMobilite mobilite;
		int32 pasChuteRestants;         // de 72 a 0 pendant une chute, 0 sinon
		float32 endurance;              // de 0 (epuise) a 1 (repose)
		float32 rayon;                  // rayon de collision

		NkEtatEnfant()
			: identifiant(0)
			, humain(false)
			, local(false)
			, position(0.0f, 0.0f)
			, positionPrecedente(0.0f, 0.0f)
			, orientation(0.0f, 1.0f)
			, vitesse(0.0f)
			, camp(NK_Camp_Sain)
			, avancementTransition(0.0f)
			, mobilite(NK_Mobilite_Normale)
			, pasChuteRestants(0)
			, endurance(1.0f)
			, rayon(12.0f)
		{
		}
	};

	struct NkEtatPartie
	{
		NkEtatEnfant enfants[NB_ENFANTS_MAX];
		int32 nbEnfants;

		int32 pasCourant;               // numero du pas de simulation
		int32 manche;                   // de 1 a nbManches
		int32 nbManches;
		NkEtatManche etatManche;
		NkRaisonFin raisonFin;          // valable une fois la manche terminee
		int32 pasRestants;              // avant la cloche
		int32 dureeManche;              // en pas, pour calculer la barre de temps
		int32 virusDeDepart;            // identifiant de l'enfant en virus au debut de la manche

		int32 nbJoueurs;                // un score par joueur humain
		int32 scores[NB_JOUEURS_MAX];
		bool partieTerminee;
		int32 vainqueur;                // identifiant du joueur gagnant, ou VAINQUEUR_AUCUN

		// Le nombre d'enfants sains n'est pas stocke : il se deduit des camps,
		// et deux copies d'une meme information finissent toujours par diverger.

		NkEtatPartie()
			: nbEnfants(0)
			, pasCourant(0)
			, manche(1)
			, nbManches(5)
			, etatManche(NK_EtatManche_EnAttente)
			, raisonFin(NK_RaisonFin_Aucune)
			, pasRestants(0)
			, dureeManche(0)
			, virusDeDepart(0)
			, nbJoueurs(1)
			, partieTerminee(false)
			, vainqueur(VAINQUEUR_AUCUN)
		{
			for (int32 i = 0; i < NB_JOUEURS_MAX; ++i)
			{
				scores[i] = 0;
			}
		}
	};
}

#endif // __NKJEU_REGLES_NKETATPARTIE_H__
