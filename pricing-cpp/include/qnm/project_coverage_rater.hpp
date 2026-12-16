// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project coverage inputs as supplied by the quoting front ends.
struct ProjectCoverageInput {
    std::string coverage_no{};
    std::string project_ref{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    double deductible_amount{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string status_code{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    bool cancelled_flag{};
    std::string country_code{};
};

/// ProjectCoverageRater re-rates project coverage for the monthly bordereau.
class ProjectCoverageRater {
public:
    explicit ProjectCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectCoverageInput& in) const;
    double rateDiscountForPeril(const ProjectCoverageInput& in) const;
    double rateExcessByAge(const ProjectCoverageInput& in) const;
    double rateSurcharge(const ProjectCoverageInput& in) const;
    double rateReserveForTerm(const ProjectCoverageInput& in) const;
    double rateLevyByAge(const ProjectCoverageInput& in) const;
    double rateBrokerageByClass(const ProjectCoverageInput& in) const;
    double rateBrokerageByAge(const ProjectCoverageInput& in) const;
    double rateBrokerageForPeril(const ProjectCoverageInput& in) const;
    std::vector<std::string> validate(const ProjectCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
