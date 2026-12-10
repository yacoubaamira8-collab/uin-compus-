#include <optional>
#include <print>
#include <string>
#include <utility>

// ============================================================================
// PARTIE A : Le losange avec héritage virtuel
// ============================================================================
class PersonneBase {
public:
    explicit PersonneBase(std::string nom) : nom_{std::move(nom)} {
        std::println("  + PersonneBase({})", nom_);
    }
    [[nodiscard]] const std::string& nom() const { return nom_; }

private:
    std::string nom_;
};

class EtudiantLosange : public virtual PersonneBase {
public:
    EtudiantLosange(std::string nom, std::string matricule)
        : PersonneBase{nom}, matricule_{std::move(matricule)} {
        std::println("  + EtudiantLosange({})", matricule_);
    }
    [[nodiscard]] const std::string& matricule() const { return matricule_; }

private:
    std::string matricule_;
};

class EmployeLosange : public virtual PersonneBase {
public:
    EmployeLosange(std::string nom, long long indemnite)
        : PersonneBase{nom}, indemnite_{indemnite} {
        std::println("  + EmployeLosange({} F)", indemnite_);
    }
    [[nodiscard]] long long indemnite() const { return indemnite_; }

private:
    long long indemnite_;
};

class MoniteurLosange : public EtudiantLosange, public EmployeLosange {
public:
    // Avec une base virtuelle, la classe la plus dérivée construit PersonneBase directement
    MoniteurLosange(const std::string& nom, std::string matricule, long long indemnite,
                    std::string ue)
        : PersonneBase{nom},
          EtudiantLosange{nom, std::move(matricule)},
          EmployeLosange{nom, indemnite},
          ueEncadree_{std::move(ue)} {
        std::println("  + MoniteurLosange({})", ueEncadree_);
    }
    [[nodiscard]] const std::string& ueEncadree() const { return ueEncadree_; }

private:
    std::string ueEncadree_;
};

// ============================================================================
// PARTIE B : Modélisation par composition (recommandée)
// ============================================================================
struct ContratMonitorat {
    long long indemnite;
    std::string ueEncadree;
};

class PersonneSimple {
public:
    explicit PersonneSimple(std::string nom) : nom_{std::move(nom)} {}
    [[nodiscard]] const std::string& nom() const { return nom_; }

private:
    std::string nom_;
};

class EtudiantCompo : public PersonneSimple {
public:
    EtudiantCompo(std::string nom, std::string matricule)
        : PersonneSimple{std::move(nom)}, matricule_{std::move(matricule)} {}

    [[nodiscard]] const std::string& matricule() const { return matricule_; }

    void signerContrat(ContratMonitorat contrat) { monitorat_ = std::move(contrat); }
    void terminerContrat() { monitorat_.reset(); }

    [[nodiscard]] bool estMoniteur() const { return monitorat_.has_value(); }
    [[nodiscard]] const std::optional<ContratMonitorat>& monitorat() const { return monitorat_; }

private:
    std::string matricule_;
    std::optional<ContratMonitorat> monitorat_;
};

int main() {
    std::println("=== Partie A : Moniteur avec héritage virtuel ===");
    MoniteurLosange m{"Garba", "UIN-2026-042", 45'000, "INF201"};
    std::println("Nom partagé : {}", m.nom());
    std::println("sizeof(MoniteurLosange) = {}", sizeof(MoniteurLosange));

    std::println("\n=== Partie B : Étudiant avec contrat optionnel (composition) ===");
    EtudiantCompo e{"Garba", "UIN-2026-042"};
    std::println("Avant contrat -> estMoniteur : {}", e.estMoniteur());

    e.signerContrat(ContratMonitorat{.indemnite = 45'000, .ueEncadree = "INF201"});
    if (e.estMoniteur()) {
        std::println("{} encadre {} pour {} F",
                     e.nom(), e.monitorat()->ueEncadree, e.monitorat()->indemnite);
    }

    e.terminerContrat();
    std::println("Après fin du contrat -> estMoniteur : {}", e.estMoniteur());

    return 0;
}
