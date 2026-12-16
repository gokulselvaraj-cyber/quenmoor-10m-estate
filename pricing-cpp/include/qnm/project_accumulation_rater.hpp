// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project accumulation inputs as supplied by the quoting front ends.
struct ProjectAccumulationInput {
    std::string accumulation_no{};
    std::string project_ref{};
    double gross_amount{};
    int priority{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    double rate_pct{};
};

/// ProjectAccumulationRater screens project accumulation when the vessel changes flag.
class ProjectAccumulationRater {
public:
    explicit ProjectAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectAccumulationInput& in) const;
    double rateReserveForPeril(const ProjectAccumulationInput& in) const;
    double rateLoadingForPeril(const ProjectAccumulationInput& in) const;
    double rateReserveByRoute(const ProjectAccumulationInput& in) const;
    double rateReserveForTerm(const ProjectAccumulationInput& in) const;
    std::vector<std::string> validate(const ProjectAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
