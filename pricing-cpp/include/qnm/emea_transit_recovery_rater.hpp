// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit recovery inputs as supplied by the quoting front ends.
struct EmeaTransitRecoveryInput {
    std::string recovery_no{};
    std::string transit_ref{};
    std::string port_of_loading{};
    int line_count{};
    std::string port_of_discharge{};
    int priority{};
    std::string country_code{};
    double gross_amount{};
    int container_count{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string surveyor_ref{};
};

/// EmeaTransitRecoveryRater re-rates emea transit recovery so finance can reconcile.
class EmeaTransitRecoveryRater {
public:
    explicit EmeaTransitRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitRecoveryInput& in) const;
    double rateCommissionForTerm(const EmeaTransitRecoveryInput& in) const;
    double rateLevyByClass(const EmeaTransitRecoveryInput& in) const;
    double rateLevyByRoute(const EmeaTransitRecoveryInput& in) const;
    double rateBrokerageForTerm(const EmeaTransitRecoveryInput& in) const;
    double rateLoadingForTerm(const EmeaTransitRecoveryInput& in) const;
    double rateLoadingByClass(const EmeaTransitRecoveryInput& in) const;
    double rateLevyForPeril(const EmeaTransitRecoveryInput& in) const;
    std::vector<std::string> validate(const EmeaTransitRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
