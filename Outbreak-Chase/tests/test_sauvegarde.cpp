// -----------------------------------------------------------------------------
// FICHIER: test/test_sauvegarde.cpp
// DESCRIPTION: Tests console de NkSauvegarde : aller-retour champ par champ,
//              fichier absent, fichier tronque a toutes les longueurs,
//              fichier dont une valeur est hors des bornes du contrat.
// AUTEUR: <MOUKEKA SOFO CALEB NATHAN>
// -----------------------------------------------------------------------------

#include <cstdio>
#include <cstring>

#include "regles/NkSauvegarde.h"
#include "test/NkTestOutils.h"

namespace jeu
{
namespace tests
{
namespace
{
	const char *FICHIER_TEST = "nk_test_sauvegarde.tmp";
	const char *FICHIER_ABIME = "nk_test_sauvegarde_abime.tmp";

	// Positions dans le fichier, d'apres le format decrit dans NkSauvegarde.h.
	const long DECALAGE_MARQUE = 0;
	const long DECALAGE_NB_ENFANTS = 8;
	const long DECALAGE_CAMP_ENFANT_0 = 12 + 40;        // identifiant, 2 booleens, 3 vecteurs, vitesse, puis le camp
	const long DECALAGE_ENDURANCE_ENFANT_0 = 12 + 52;

	// Une partie remplie a la main, avec des valeurs toutes differentes : si deux champs
	// etaient intervertis a la relecture, la comparaison le verrait.
	NkEtatPartie PartieExemple()
	{
		NkEtatPartie p;
		p.nbEnfants = 10;

		for (int32 i = 0; i < p.nbEnfants; ++i)
		{
			NkEtatEnfant &e = p.enfants[i];
			e.identifiant = i;
			e.humain = (i < 2);
			e.local = (i == 0);
			e.position = NkVec2f(100.5f + 10.25f * i, 200.125f + 3.5f * i);
			e.positionPrecedente = NkVec2f(99.75f + 10.25f * i, 199.5f + 3.5f * i);
			e.orientation = NkVec2f(0.6f, -0.8f);
			e.vitesse = 120.0f + i;
			e.camp = static_cast<NkCamp>(i % 3);
			e.avancementTransition = (e.camp == NK_Camp_Transition) ? 0.375f : 0.0f;
			e.mobilite = static_cast<NkMobilite>((i + 1) % 3);
			e.pasChuteRestants = (e.mobilite == NK_Mobilite_AuSol) ? 72 - i : 0;
			e.endurance = 1.0f - 0.0625f * i;
			e.rayon = 12.0f;
		}

		p.pasCourant = 1234;
		p.manche = 3;
		p.nbManches = 5;
		p.etatManche = NK_EtatManche_EnCours;
		p.raisonFin = NK_RaisonFin_Aucune;
		p.pasRestants = 1500;
		p.dureeManche = 2700;
		p.virusDeDepart = 4;
		p.nbJoueurs = 2;
		p.scores[0] = 70;
		p.scores[1] = -15;
		p.partieTerminee = false;
		p.vainqueur = VAINQUEUR_AUCUN;
		return p;
	}

	// Egalite exacte, pas a une tolerance pres : le fichier recopie les octets des
	// flottants, la relecture doit donc redonner exactement les memes valeurs.
	bool MemeVecteur(const NkVec2f &a, const NkVec2f &b)
	{
		return a.x == b.x && a.y == b.y;
	}

	bool MemeEnfant(const NkEtatEnfant &a, const NkEtatEnfant &b)
	{
		return a.identifiant == b.identifiant
			&& a.humain == b.humain
			&& a.local == b.local
			&& MemeVecteur(a.position, b.position)
			&& MemeVecteur(a.positionPrecedente, b.positionPrecedente)
			&& MemeVecteur(a.orientation, b.orientation)
			&& a.vitesse == b.vitesse
			&& a.camp == b.camp
			&& a.avancementTransition == b.avancementTransition
			&& a.mobilite == b.mobilite
			&& a.pasChuteRestants == b.pasChuteRestants
			&& a.endurance == b.endurance
			&& a.rayon == b.rayon;
	}

	// Ecrase quelques octets d'un fichier existant pour simuler une corruption.
	void Corrompre(const char *chemin, long decalage, const void *octets, size_t taille)
	{
		std::FILE *f = std::fopen(chemin, "r+b");

		if (f == nullptr)
		{
			return;
		}

		std::fseek(f, decalage, SEEK_SET);
		std::fwrite(octets, 1, taille, f);
		std::fclose(f);
	}

	// Recopie les premiers octets d'un fichier dans un autre. Rend le nombre d'octets copies.
	size_t Tronquer(const char *source, const char *destination, size_t longueur)
	{
		char tampon[4096];
		std::FILE *entree = std::fopen(source, "rb");

		if (entree == nullptr)
		{
			return 0;
		}

		const size_t lus = std::fread(tampon, 1, sizeof(tampon), entree);
		std::fclose(entree);

		const size_t aEcrire = (longueur < lus) ? longueur : lus;
		std::FILE *sortie = std::fopen(destination, "wb");

		if (sortie == nullptr)
		{
			return 0;
		}

		const size_t ecrits = std::fwrite(tampon, 1, aEcrire, sortie);
		std::fclose(sortie);
		return ecrits;
	}

	size_t TailleFichier(const char *chemin)
	{
		std::FILE *f = std::fopen(chemin, "rb");

		if (f == nullptr)
		{
			return 0;
		}

		std::fseek(f, 0, SEEK_END);
		const long taille = std::ftell(f);
		std::fclose(f);
		return taille < 0 ? 0 : static_cast<size_t>(taille);
	}

	void TestAllerRetour()
	{
		const NkEtatPartie avant = PartieExemple();
		NkEtatPartie apres;

		Verifier(NkSauvegarde::Sauvegarder(avant, FICHIER_TEST), "aller-retour : sauvegarde reussie");
		Verifier(NkSauvegarde::Charger(FICHIER_TEST, apres), "aller-retour : chargement reussi");

		Verifier(apres.nbEnfants == avant.nbEnfants, "aller-retour : nombre d'enfants");

		// Un enfant par ligne : en cas d'echec on voit tout de suite lequel.
		for (int32 i = 0; i < avant.nbEnfants; ++i)
		{
			char libelle[64];
			std::snprintf(libelle, sizeof(libelle), "aller-retour : enfant %d identique champ par champ", i);
			Verifier(MemeEnfant(avant.enfants[i], apres.enfants[i]), libelle);
		}

		Verifier(apres.pasCourant == avant.pasCourant, "aller-retour : pas courant");
		Verifier(apres.manche == avant.manche && apres.nbManches == avant.nbManches, "aller-retour : manche et nombre de manches");
		Verifier(apres.etatManche == avant.etatManche && apres.raisonFin == avant.raisonFin, "aller-retour : etat et raison de fin de manche");
		Verifier(apres.pasRestants == avant.pasRestants && apres.dureeManche == avant.dureeManche, "aller-retour : chronometre");
		Verifier(apres.virusDeDepart == avant.virusDeDepart, "aller-retour : virus de depart");
		Verifier(apres.nbJoueurs == avant.nbJoueurs && apres.scores[0] == 70 && apres.scores[1] == -15, "aller-retour : scores, dont un negatif");
		Verifier(apres.partieTerminee == avant.partieTerminee && apres.vainqueur == avant.vainqueur, "aller-retour : fin de partie et vainqueur");
	}

	void TestPartieTerminee()
	{
		NkEtatPartie avant = PartieExemple();
		avant.partieTerminee = true;
		avant.manche = 5;
		avant.etatManche = NK_EtatManche_Terminee;
		avant.raisonFin = NK_RaisonFin_ContaminationGenerale;
		avant.vainqueur = 1;

		NkEtatPartie apres;
		const bool ok = NkSauvegarde::Sauvegarder(avant, FICHIER_TEST) && NkSauvegarde::Charger(FICHIER_TEST, apres);
		Verifier(ok && apres.partieTerminee && apres.vainqueur == 1 && apres.raisonFin == NK_RaisonFin_ContaminationGenerale, "partie terminee : vainqueur et raison conserves");
	}

	void TestPartieSolo()
	{
		NkEtatPartie avant = PartieExemple();
		avant.nbJoueurs = 1;
		avant.scores[1] = 0;

		NkEtatPartie apres;
		const bool ok = NkSauvegarde::Sauvegarder(avant, FICHIER_TEST) && NkSauvegarde::Charger(FICHIER_TEST, apres);
		Verifier(ok && apres.nbJoueurs == 1 && apres.scores[0] == 70, "partie solo : un seul joueur conserve");
	}

	void TestFichierAbsent()
	{
		NkEtatPartie etat = PartieExemple();
		etat.manche = 42;

		Verifier(!NkSauvegarde::Charger("nk_fichier_qui_n_existe_pas.tmp", etat), "fichier absent : chargement refuse");
		Verifier(etat.manche == 42 && etat.nbEnfants == 10, "fichier absent : l'etat de l'appelant n'est pas touche");
		Verifier(!NkSauvegarde::Charger(nullptr, etat), "chemin nul : chargement refuse sans planter");
		Verifier(!NkSauvegarde::Sauvegarder(etat, nullptr), "chemin nul : sauvegarde refusee sans planter");
	}

	// Un fichier coupe n'importe ou (disque plein, copie interrompue) doit toujours etre refuse.
	void TestFichierTronque()
	{
		NkSauvegarde::Sauvegarder(PartieExemple(), FICHIER_TEST);
		const size_t taille = TailleFichier(FICHIER_TEST);
		int32 acceptes = 0;

		for (size_t longueur = 0; longueur < taille; ++longueur)
		{
			NkEtatPartie etat;
			Tronquer(FICHIER_TEST, FICHIER_ABIME, longueur);

			if (NkSauvegarde::Charger(FICHIER_ABIME, etat))
			{
				++acceptes;
			}
		}

		Verifier(taille == 704, "taille du fichier : 704 octets pour 10 enfants et 2 joueurs");
		Verifier(acceptes == 0, "fichier tronque a chacune des 704 longueurs : toujours refuse");
	}

	// Chaque corruption part d'un fichier sain, puis une seule valeur est rendue invalide.
	void TestValeursInvalides()
	{
		NkEtatPartie etat = PartieExemple();
		NkEtatPartie intact = PartieExemple();

		const int32 mauvaiseMarque = 0;
		NkSauvegarde::Sauvegarder(etat, FICHIER_ABIME);
		Corrompre(FICHIER_ABIME, DECALAGE_MARQUE, &mauvaiseMarque, sizeof(mauvaiseMarque));
		Verifier(!NkSauvegarde::Charger(FICHIER_ABIME, etat), "valeur invalide : mauvaise marque de fichier");

		const int32 tropDEnfants = 99;
		NkSauvegarde::Sauvegarder(etat, FICHIER_ABIME);
		Corrompre(FICHIER_ABIME, DECALAGE_NB_ENFANTS, &tropDEnfants, sizeof(tropDEnfants));
		Verifier(!NkSauvegarde::Charger(FICHIER_ABIME, etat), "valeur invalide : 99 enfants annonces");

		const int32 campInconnu = 7;
		NkSauvegarde::Sauvegarder(etat, FICHIER_ABIME);
		Corrompre(FICHIER_ABIME, DECALAGE_CAMP_ENFANT_0, &campInconnu, sizeof(campInconnu));
		Verifier(!NkSauvegarde::Charger(FICHIER_ABIME, etat), "valeur invalide : camp inconnu");

		const float32 enduranceTropHaute = 2.0f;
		NkSauvegarde::Sauvegarder(etat, FICHIER_ABIME);
		Corrompre(FICHIER_ABIME, DECALAGE_ENDURANCE_ENFANT_0, &enduranceTropHaute, sizeof(enduranceTropHaute));
		Verifier(!NkSauvegarde::Charger(FICHIER_ABIME, etat), "valeur invalide : endurance 2.0 (le contrat dit entre 0 et 1)");

		const unsigned char nonUnNombre[4] = { 0x00, 0x00, 0xC0, 0x7F };
		NkSauvegarde::Sauvegarder(etat, FICHIER_ABIME);
		Corrompre(FICHIER_ABIME, DECALAGE_ENDURANCE_ENFANT_0, nonUnNombre, sizeof(nonUnNombre));
		Verifier(!NkSauvegarde::Charger(FICHIER_ABIME, etat), "valeur invalide : endurance qui n'est pas un nombre (NaN)");

		// Aucun des refus precedents n'a le droit d'avoir modifie l'etat de l'appelant.
		Verifier(MemeEnfant(etat.enfants[0], intact.enfants[0]) && etat.manche == intact.manche, "valeurs invalides : l'etat de l'appelant reste intact");
	}
}

	void ExecuterTestsSauvegarde()
	{
		std::printf("-- Sauvegarde --\n");
		TestAllerRetour();
		TestPartieTerminee();
		TestPartieSolo();
		TestFichierAbsent();
		TestFichierTronque();
		TestValeursInvalides();

		// Les fichiers de travail ne doivent pas rester dans le dossier du projet.
		std::remove(FICHIER_TEST);
		std::remove(FICHIER_ABIME);
	}
}
}
