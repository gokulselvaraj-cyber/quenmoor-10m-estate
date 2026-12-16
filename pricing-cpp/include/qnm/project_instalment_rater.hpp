// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project instalment inputs as supplied by the quoting front ends.
struct ProjectInstalmentInput {
    std::string instalment_no{};
    std::string project_ref{};
    std::string expiry_date{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string settlement_date{};
    double exposure_amount{};
};

/// ProjectInstalmentRater screens project instalment for the nightly close.
class ProjectInstalmentRater {
public:
    explicit ProjectInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectInstalmentInput& in) const;
    double rateDiscountByRoute(const ProjectInstalmentInput& in) const;
    double rateSurchargeByAge(const ProjectInstalmentInput& in) const;
    double rateExcessForPeril(const ProjectInstalmentInput& in) const;
    double rateSurchargeForTerm(const ProjectInstalmentInput& in) const;
    double rateLevy(const ProjectInstalmentInput& in) const;
    double rateReserve(const ProjectInstalmentInput& in) const;
    double rateReserveForPeril(const ProjectInstalmentInput& in) const;
    double rateBrokerageByAge(const ProjectInstalmentInput& in) const;
    double rateBrokerageByClass(const ProjectInstalmentInput& in) const;
    double rateBrokerageByRoute(const ProjectInstalmentInput& in) const;
    std::vector<std::string> validate(const ProjectInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
