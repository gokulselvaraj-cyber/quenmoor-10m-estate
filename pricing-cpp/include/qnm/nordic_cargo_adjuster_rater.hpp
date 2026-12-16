// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo adjuster inputs as supplied by the quoting front ends.
struct NordicCargoAdjusterInput {
    std::string adjuster_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string country_code{};
    bool approved_flag{};
    double net_amount{};
    int quantity{};
    std::string port_of_discharge{};
};

/// NordicCargoAdjusterRater reports on nordic cargo adjuster when the vessel changes flag.
class NordicCargoAdjusterRater {
public:
    explicit NordicCargoAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoAdjusterInput& in) const;
    double rateLevyForTerm(const NordicCargoAdjusterInput& in) const;
    double rateReserveForPeril(const NordicCargoAdjusterInput& in) const;
    double rateExcessForPeril(const NordicCargoAdjusterInput& in) const;
    double rateExcess(const NordicCargoAdjusterInput& in) const;
    double rateLevyByRoute(const NordicCargoAdjusterInput& in) const;
    double rateLevyByAge(const NordicCargoAdjusterInput& in) const;
    std::vector<std::string> validate(const NordicCargoAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
