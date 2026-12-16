// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine adjuster inputs as supplied by the quoting front ends.
struct AmerMarineAdjusterInput {
    std::string adjuster_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    int priority{};
    std::string remarks{};
    int quantity{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string created_ts{};
    double rate_pct{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string contact_email{};
};

/// AmerMarineAdjusterRater flags amer marine adjuster so finance can reconcile.
class AmerMarineAdjusterRater {
public:
    explicit AmerMarineAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineAdjusterInput& in) const;
    double rateReserveForTerm(const AmerMarineAdjusterInput& in) const;
    double rateBrokerageForPeril(const AmerMarineAdjusterInput& in) const;
    double rateLoading(const AmerMarineAdjusterInput& in) const;
    double rateCommissionByRoute(const AmerMarineAdjusterInput& in) const;
    double rateReserveByClass(const AmerMarineAdjusterInput& in) const;
    double rateSurchargeForTerm(const AmerMarineAdjusterInput& in) const;
    double rateLevy(const AmerMarineAdjusterInput& in) const;
    double rateSurchargeForPeril(const AmerMarineAdjusterInput& in) const;
    double rateExcess(const AmerMarineAdjusterInput& in) const;
    std::vector<std::string> validate(const AmerMarineAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
