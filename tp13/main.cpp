#include "notificateur.hpp"
#include <exception>
#include <memory>
#include <print>
#include <string_view>
#include <vector>

int main()
{
    std::vector<std::unique_ptr<Notificateur>> canaux;
    canaux.push_back(std::make_unique<NotificateurSMS>());
    canaux.push_back(std::make_unique<NotificateurCourriel>());

    constexpr std::string_view message =
        "UIN : les résultats du semestre 1 sont disponibles sur votre espace.";

    const auto tenter = [&](Notificateur& n, std::string_view destinataire) {
        try {
            n.envoyer(destinataire, message);
        } catch (const std::exception& e) {
            std::println(stderr, "Échec : {}", e.what());
        }
    };

    tenter(*canaux[0], "+22790123456");
    tenter(*canaux[0], "90123456");
    tenter(*canaux[1], "a.moussa@etudiant.uin.ne");
    tenter(*canaux[1], "adresse-invalide");

    std::println("\nStatistiques :");
    for (const auto& n : canaux) {
        std::println("  {:<9} {} envoi(s)", n->canal(), n->nombreEnvois());
    }

    std::println("\nAccusés de réception :");
    for (const auto& n : canaux) {
        if (const auto* suivi = dynamic_cast<const AvecAccuseReception*>(n.get())) {
            std::println("  {} : reçu = {}", n->canal(), suivi->accuseRecu("a.moussa@etudiant.uin.ne"));
        } else {
            std::println("  {} : non pris en charge", n->canal());
        }
    }

    return 0;
}
