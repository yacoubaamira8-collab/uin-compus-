#include "uincampus/uincampus.hpp"
#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <string>
#include <string_view>
struct UEPlanifiee {
    uin::UE ue;
    std::unique_ptr<uin::ModeEvaluation> evaluation;
};

[[nodiscard]] std::unique_ptr<uin::ModeEvaluation> saisirModeEvaluation()
{
    std::println("  Mode d'évaluation : 1. Examen seul | 2. Contrôle continu + examen | 3. Moyenne de devoirs");
    switch (uin::lireEntier("  Choix (1 à 3) : ", 1, 3)) {
    case 1:
        return std::make_unique<uin::ExamenSeul>();
    case 2: {
        const int pourcentage = uin::lireEntier("  Poids du contrôle continu en % (10 à 90) : ", 10, 90);
        return std::make_unique<uin::ControleContinuEtExamen>(pourcentage / 100.0);
    }
    default: {
        const int nombre = uin::lireEntier("  Nombre de devoirs (2 à 10) : ", 2, 10);
        return std::make_unique<uin::MoyenneDesDevoirs>(nombre);
    }
    }
}

[[nodiscard]] uin::Note saisirNoteFinale(const UEPlanifiee& planifiee)
{
    const auto& [ue, evaluation] = planifiee;
    std::vector<uin::Note> epreuves;
    epreuves.reserve(evaluation->nombreEpreuves());
    for (std::size_t k{0}; k < evaluation->nombreEpreuves(); ++k) {
        epreuves.emplace_back(uin::lireNote(
            std::format("  {} — {} : ", ue.code(), evaluation->libelleEpreuve(k))));
    }
    return evaluation->noteFinale(epreuves);
}

void afficherSignataire(std::string_view role, const uin::Personne& personne)
{
    std::println("{:<26}{} ({})", role, personne.nomComplet(), personne.statut());
}

void afficherAnnuaire(std::span<const uin::Personne* const> personnes)
{
    std::println("\n{:=<64}", "");
    std::println("Annuaire ({} personnes)", personnes.size());
    std::println("{:=<64}", "");
    for (const uin::Personne* p : personnes) {
        std::println("{:<26}{}", p->statut(), p->nomComplet());
    }
}
namespace {

[[nodiscard]] uin::EtatCivil saisirEtatCivil()
{
    return uin::EtatCivil{
        .nom = uin::lireTexteNonVide("  Nom : "),
        .prenom = uin::lireTexteNonVide("  Prénom : "),
    };
}

[[nodiscard]] uin::Grade saisirGrade()
{
    std::println("  1. Assistant | 2. Maître-assistant | 3. Maître de conférences | 4. Professeur");
    return static_cast<uin::Grade>(uin::lireEntier("  Grade (1 à 4) : ", 1, 4) - 1);
}

void afficherSignataire(std::string_view role, const uin::Personne& personne)
{
    // Type statique Personne& : appelle Personne::nomComplet() (sans titre)
    std::println("{:<26}{}", role, personne.nomComplet());
}

void afficherReleve(const uin::Etudiant& etudiant,
                    const uin::Enseignant& responsable,
                    const uin::Administratif& agent)
{
    std::println("\n{:=<72}", "");
    std::println("Relevé de notes — {} ({})", etudiant.nomComplet(), etudiant.matricule());
    std::println("{:=<72}", "");
    std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}",
                 "Code", "Intitulé", "Coef", "Crédits", "Note", "Statut");
    std::println("{:-<72}", "");

    for (const auto& [ue, note] : etudiant.resultats()) {
        std::println("{:<8} {:<30} {:>5.1f} {:>8} {:>6.2f} {}",
                     ue.code(), ue.intitule(), ue.coefficient(), ue.credits(),
                     note.valeur(), note.estValidante() ? "Validée" : "Non validée");
    }
    std::println("{:-<72}", "");

    if (etudiant.aDesResultats()) {
        std::println("Moyenne : {:.2f} | Crédits : {} / {} | Mention : {}",
                     uin::arrondir(etudiant.moyenne()),
                     etudiant.creditsObtenus(), etudiant.creditsInscrits(),
                     uin::libelle(etudiant.mention()));
    }

    std::println("\nResponsable pédagogique : {} ({})", responsable.nomComplet(), responsable.grade());
    std::println("{:-<72}", "");
    afficherSignataire("Visa du responsable :", responsable);
    afficherSignataire("Établi par :", agent);
}

[[nodiscard]] uin::UE saisirUE(int numero)
{
    std::println("\n--- UE {} ---", numero);
    std::string code = uin::lireTexteNonVide("  Code : ");
    std::string intitule = uin::lireTexteNonVide("  Intitulé : ");
    const int credits = uin::lireEntier("  Crédits (1 à 30) : ", 1, 30);
    const int coef = uin::lireEntier("  Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);

    if (coef == 0) {
        return uin::UE{std::move(code), std::move(intitule), credits};
    }
    return uin::UE{std::move(code), std::move(intitule), credits, static_cast<double>(coef)};
}

} // namespace

int main()
{
    try {
        std::println("UIN-Campus {} — Gestion académique (Chapitre 12)\n", uin::version());

        std::println("Responsable pédagogique :");
        uin::EtatCivil ecResp = saisirEtatCivil();
        const uin::Grade gradeResp = saisirGrade();
        const uin::Enseignant responsable{
            std::move(ecResp), gradeResp, uin::lireTexteNonVide("  Spécialité : ")};

        std::println("\nAgent de scolarité :");
        const uin::Administratif agent{
            saisirEtatCivil(), "Scolarité", uin::lireTexteNonVide("  Fonction : ")};

        std::println("\nÉtudiant :");
        const std::string matricule = uin::lireTexteNonVide("  Matricule : ");
        uin::EtatCivil ecEtu = saisirEtatCivil();
        uin::Etudiant etudiant{
            uin::Identite{.matricule = matricule, .nom = std::move(ecEtu.nom), .prenom = std::move(ecEtu.prenom)}};

        const int nbUE = uin::lireEntier("\nNombre d'UE (1 à 30) : ", 1, 30);
        for (int i{1}; i <= nbUE; ++i) {
            const uin::UE ue = saisirUE(i);
            const double rawNote = uin::lireNote("  Note sur 20 : ");
            etudiant.enregistrerResultat(ue, uin::Note{rawNote});
        }

        afficherReleve(etudiant, responsable, agent);

    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
        return EXIT_FAILURE;
        
    }

    return EXIT_SUCCESS;
}
