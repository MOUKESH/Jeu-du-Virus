// -----------------------------------------------------------------------------
// FICHIER: regles/NkSauvegarde.cpp
// DESCRIPTION: Implementation de la sauvegarde decrite dans NkSauvegarde.h.
// AUTEUR: <MOUKEKA SOFO CALAEB NATHAN>
// -----------------------------------------------------------------------------

#include "regles/NkSauvegarde.h"

#include <cstdio>

namespace jeu
{
	namespace
	{
		const int32 MARQUE = 0x4E4B5653;
		const int32 VERSION = 1;

		bool EcrireEntier(std::FILE *fichier, int32 valeur)
		{
			return std::fwrite(&valeur, sizeof(valeur), 1, fichier) == 1;
		}

		bool EcrireFlottant(std::FILE *fichier, float32 valeur)
		{
			return std::fwrite(&valeur, sizeof(valeur), 1, fichier) == 1;
		}

		// Un booleen occupe un entier entier : le format garde ainsi des cases de taille unique.
		bool EcrireBooleen(std::FILE *fichier, bool valeur)
		{
			return EcrireEntier(fichier, valeur ? 1 : 0);
		}

		bool EcrireVecteur(std::FILE *fichier, const NkVec2f &valeur)
		{
			return EcrireFlottant(fichier, valeur.x) && EcrireFlottant(fichier, valeur.y);
		}

		bool LireEntier(std::FILE *fichier, int32 &valeur)
		{
			return std::fread(&valeur, sizeof(valeur), 1, fichier) == 1;
		}

		// Toute lecture d'un entier a borne passe par ici : c'est la qu'on refuse un fichier incoherent.
		bool LireEntierBorne(std::FILE *fichier, int32 &valeur, int32 minimum, int32 maximum)
		{
			int32 lu = 0;

			if (!LireEntier(fichier, lu))
			{
				return false;
			}

			if (lu < minimum || lu > maximum)
			{
				return false;
			}

			valeur = lu;
			return true;
		}

		// Les comparaisons sont ecrites sous la forme "dans l'intervalle" pour qu'un
		// nombre invalide (NaN) soit refuse lui aussi : toute comparaison avec NaN est fausse.
		bool LireFlottantBorne(std::FILE *fichier, float32 &valeur, float32 minimum, float32 maximum)
		{
			float32 lu = 0.0f;

			if (std::fread(&lu, sizeof(lu), 1, fichier) != 1)
			{
				return false;
			}

			if (!(lu >= minimum && lu <= maximum))
			{
				return false;
			}

			valeur = lu;
			return true;
		}

		bool LireBooleen(std::FILE *fichier, bool &valeur)
		{
			int32 brut = 0;

			if (!LireEntierBorne(fichier, brut, 0, 1))
			{
				return false;
			}

			valeur = (brut == 1);
			return true;
		}

		bool LireVecteur(std::FILE *fichier, NkVec2f &valeur)
		{
			const float32 limite = 100000.0f;
			float32 x = 0.0f;
			float32 y = 0.0f;

			if (!LireFlottantBorne(fichier, x, -limite, limite))
			{
				return false;
			}

			if (!LireFlottantBorne(fichier, y, -limite, limite))
			{
				return false;
			}

			valeur = NkVec2f(x, y);
			return true;
		}

		bool EcrireEnfant(std::FILE *fichier, const NkEtatEnfant &e)
		{
			return EcrireEntier(fichier, e.identifiant)
				&& EcrireBooleen(fichier, e.humain)
				&& EcrireBooleen(fichier, e.local)
				&& EcrireVecteur(fichier, e.position)
				&& EcrireVecteur(fichier, e.positionPrecedente)
				&& EcrireVecteur(fichier, e.orientation)
				&& EcrireFlottant(fichier, e.vitesse)
				&& EcrireEntier(fichier, static_cast<int32>(e.camp))
				&& EcrireFlottant(fichier, e.avancementTransition)
				&& EcrireEntier(fichier, static_cast<int32>(e.mobilite))
				&& EcrireEntier(fichier, e.pasChuteRestants)
				&& EcrireFlottant(fichier, e.endurance)
				&& EcrireFlottant(fichier, e.rayon);
		}

		bool LireEnfant(std::FILE *fichier, NkEtatEnfant &e)
		{
			int32 camp = 0;
			int32 mobilite = 0;

			// Les bornes reprennent celles du contrat : endurance et avancement entre 0 et 1,
			// chute de 0 a 72 pas, identifiant de 0 a 9.
			const bool ok = LireEntierBorne(fichier, e.identifiant, 0, NB_ENFANTS_MAX - 1)
				&& LireBooleen(fichier, e.humain)
				&& LireBooleen(fichier, e.local)
				&& LireVecteur(fichier, e.position)
				&& LireVecteur(fichier, e.positionPrecedente)
				&& LireVecteur(fichier, e.orientation)
				&& LireFlottantBorne(fichier, e.vitesse, 0.0f, 10000.0f)
				&& LireEntierBorne(fichier, camp, NK_Camp_Sain, NK_Camp_Virus)
				&& LireFlottantBorne(fichier, e.avancementTransition, 0.0f, 1.0f)
				&& LireEntierBorne(fichier, mobilite, NK_Mobilite_Normale, NK_Mobilite_AuSol)
				&& LireEntierBorne(fichier, e.pasChuteRestants, 0, 72)
				&& LireFlottantBorne(fichier, e.endurance, 0.0f, 1.0f)
				&& LireFlottantBorne(fichier, e.rayon, 0.0f, 1000.0f);

			if (!ok)
			{
				return false;
			}

			e.camp = static_cast<NkCamp>(camp);
			e.mobilite = static_cast<NkMobilite>(mobilite);
			return true;
		}

		// Un fichier ouvert doit toujours etre refermé, quel que soit le chemin de sortie :
		// cette petite classe s'en charge a la place de chaque return.
		class NkFichier
		{
		public:
			NkFichier(const char *chemin, const char *mode)
				: mFichier(chemin != nullptr ? std::fopen(chemin, mode) : nullptr)
			{
			}

			~NkFichier()
			{
				if (mFichier != nullptr)
				{
					std::fclose(mFichier);
				}
			}

			NkFichier(const NkFichier &) = delete;
			NkFichier &operator=(const NkFichier &) = delete;

			std::FILE *Poignee() const
			{
				return mFichier;
			}

		private:
			std::FILE *mFichier;
		};
	}

	bool NkSauvegarde::Sauvegarder(const NkEtatPartie &etat, const char *chemin)
	{
		NkFichier fichier(chemin, "wb");
		std::FILE *f = fichier.Poignee();

		if (f == nullptr)
		{
			return false;
		}

		bool ok = EcrireEntier(f, MARQUE) && EcrireEntier(f, VERSION) && EcrireEntier(f, etat.nbEnfants);

		for (int32 i = 0; ok && i < etat.nbEnfants && i < NB_ENFANTS_MAX; ++i)
		{
			ok = EcrireEnfant(f, etat.enfants[i]);
		}

		ok = ok
			&& EcrireEntier(f, etat.pasCourant)
			&& EcrireEntier(f, etat.manche)
			&& EcrireEntier(f, etat.nbManches)
			&& EcrireEntier(f, static_cast<int32>(etat.etatManche))
			&& EcrireEntier(f, static_cast<int32>(etat.raisonFin))
			&& EcrireEntier(f, etat.pasRestants)
			&& EcrireEntier(f, etat.dureeManche)
			&& EcrireEntier(f, etat.virusDeDepart)
			&& EcrireEntier(f, etat.nbJoueurs);

		for (int32 i = 0; ok && i < NB_JOUEURS_MAX; ++i)
		{
			ok = EcrireEntier(f, etat.scores[i]);
		}

		return ok && EcrireBooleen(f, etat.partieTerminee) && EcrireEntier(f, etat.vainqueur);
	}

	bool NkSauvegarde::Charger(const char *chemin, NkEtatPartie &etat)
	{
		NkFichier fichier(chemin, "rb");
		std::FILE *f = fichier.Poignee();

		if (f == nullptr)
		{
			return false;
		}

		// Lecture dans une copie de travail : si le fichier est refuse a mi-chemin,
		// l'etat de l'appelant n'a jamais ete touche.
		NkEtatPartie lu;
		int32 marque = 0;
		int32 version = 0;
		int32 etatManche = 0;
		int32 raisonFin = 0;

		if (!LireEntier(f, marque) || marque != MARQUE)
		{
			return false;
		}

		if (!LireEntier(f, version) || version != VERSION)
		{
			return false;
		}

		if (!LireEntierBorne(f, lu.nbEnfants, 0, NB_ENFANTS_MAX))
		{
			return false;
		}

		for (int32 i = 0; i < lu.nbEnfants; ++i)
		{
			if (!LireEnfant(f, lu.enfants[i]))
			{
				return false;
			}
		}

		const bool ok = LireEntierBorne(f, lu.pasCourant, 0, 2000000000)
			&& LireEntierBorne(f, lu.manche, 0, 100)
			&& LireEntierBorne(f, lu.nbManches, 1, 100)
			&& LireEntierBorne(f, etatManche, NK_EtatManche_EnAttente, NK_EtatManche_Terminee)
			&& LireEntierBorne(f, raisonFin, NK_RaisonFin_Aucune, NK_RaisonFin_ContaminationGenerale)
			&& LireEntierBorne(f, lu.pasRestants, 0, 2000000000)
			&& LireEntierBorne(f, lu.dureeManche, 0, 2000000000)
			&& LireEntierBorne(f, lu.virusDeDepart, 0, NB_ENFANTS_MAX - 1)
			&& LireEntierBorne(f, lu.nbJoueurs, 1, NB_JOUEURS_MAX);

		if (!ok)
		{
			return false;
		}

		for (int32 i = 0; i < NB_JOUEURS_MAX; ++i)
		{
			// Les scores peuvent etre negatifs (le premier touche perd des points).
			if (!LireEntierBorne(f, lu.scores[i], -1000000, 1000000))
			{
				return false;
			}
		}

		if (!LireBooleen(f, lu.partieTerminee))
		{
			return false;
		}

		if (!LireEntierBorne(f, lu.vainqueur, VAINQUEUR_AUCUN, lu.nbJoueurs - 1))
		{
			return false;
		}

		lu.etatManche = static_cast<NkEtatManche>(etatManche);
		lu.raisonFin = static_cast<NkRaisonFin>(raisonFin);
		etat = lu;
		return true;
	}
}
