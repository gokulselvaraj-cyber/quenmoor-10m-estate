// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project port inputs as supplied by the quoting front ends.
struct ProjectPortInput {
    std::string port_no{};
    std::string project_ref{};
    int priority{};
    std::string broker_ref{};
    std::string effective_date{};
    int quantity{};
    std::string remarks{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string treaty_ref{};
    double gross_amount{};
};

/// ProjectPortRater re-rates project port for the monthly bordereau.
class ProjectPortRater {
public:
    explicit ProjectPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectPortInput& in) const;
    double rateLevyForTerm(const ProjectPortInput& in) const;
    double rateExcessByClass(const ProjectPortInput& in) const;
    double rateSurchargeForPeril(const ProjectPortInput& in) const;
    double rateDiscountByClass(const ProjectPortInput& in) const;
    double rateLoadingForPeril(const ProjectPortInput& in) const;
    double rateCommissionByAge(const ProjectPortInput& in) const;
    double rateDiscount(const ProjectPortInput& in) const;
    double rateLoadingByRoute(const ProjectPortInput& in) const;
    double rateExcessByAge(const ProjectPortInput& in) const;
    std::vector<std::string> validate(const ProjectPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
