// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet adjuster inputs as supplied by the quoting front ends.
struct EmeaFleetAdjusterInput {
    std::string adjuster_no{};
    std::string fleet_ref{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string status_code{};
    bool lien_flag{};
    double sum_insured{};
    int quantity{};
};

/// EmeaFleetAdjusterRater reconciles emea fleet adjuster after the broker amends the slip.
class EmeaFleetAdjusterRater {
public:
    explicit EmeaFleetAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetAdjusterInput& in) const;
    double rateExcessByAge(const EmeaFleetAdjusterInput& in) const;
    double rateReserveForTerm(const EmeaFleetAdjusterInput& in) const;
    double rateSurchargeByAge(const EmeaFleetAdjusterInput& in) const;
    double rateCommissionByRoute(const EmeaFleetAdjusterInput& in) const;
    std::vector<std::string> validate(const EmeaFleetAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
