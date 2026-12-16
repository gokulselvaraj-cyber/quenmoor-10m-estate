// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project premium inputs as supplied by the quoting front ends.
struct ProjectPremiumInput {
    std::string premium_no{};
    std::string project_ref{};
    bool lien_flag{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string cargo_class{};
    double sum_insured{};
    std::string port_of_loading{};
    bool cancelled_flag{};
};

/// ProjectPremiumRater archives project premium for the monthly bordereau.
class ProjectPremiumRater {
public:
    explicit ProjectPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectPremiumInput& in) const;
    double rateLevyForTerm(const ProjectPremiumInput& in) const;
    double rateLoading(const ProjectPremiumInput& in) const;
    double rateCommissionForPeril(const ProjectPremiumInput& in) const;
    double rateLevyByRoute(const ProjectPremiumInput& in) const;
    double rateDiscountForPeril(const ProjectPremiumInput& in) const;
    double rateSurchargeByAge(const ProjectPremiumInput& in) const;
    std::vector<std::string> validate(const ProjectPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
