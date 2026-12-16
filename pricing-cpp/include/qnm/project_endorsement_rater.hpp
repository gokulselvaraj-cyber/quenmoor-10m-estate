// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project endorsement inputs as supplied by the quoting front ends.
struct ProjectEndorsementInput {
    std::string endorsement_no{};
    std::string project_ref{};
    std::string status_code{};
    std::string updated_ts{};
    double gross_amount{};
    bool lien_flag{};
    std::string remarks{};
    bool cancelled_flag{};
    int quantity{};
    std::string cargo_class{};
};

/// ProjectEndorsementRater enriches project endorsement for the nightly close.
class ProjectEndorsementRater {
public:
    explicit ProjectEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectEndorsementInput& in) const;
    double rateLoadingByAge(const ProjectEndorsementInput& in) const;
    double rateReserveByAge(const ProjectEndorsementInput& in) const;
    double rateExcessForTerm(const ProjectEndorsementInput& in) const;
    double rateReserveByClass(const ProjectEndorsementInput& in) const;
    double rateLevyByClass(const ProjectEndorsementInput& in) const;
    double rateBrokerageForPeril(const ProjectEndorsementInput& in) const;
    double rateLoadingByRoute(const ProjectEndorsementInput& in) const;
    double rateLevy(const ProjectEndorsementInput& in) const;
    double rateLevyForTerm(const ProjectEndorsementInput& in) const;
    double rateDiscount(const ProjectEndorsementInput& in) const;
    std::vector<std::string> validate(const ProjectEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
