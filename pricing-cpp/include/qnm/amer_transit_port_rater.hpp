// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit port inputs as supplied by the quoting front ends.
struct AmerTransitPortInput {
    std::string port_no{};
    std::string transit_ref{};
    std::string remarks{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string country_code{};
    int quantity{};
    double rate_pct{};
};

/// AmerTransitPortRater screens amer transit port before it reaches the ledger.
class AmerTransitPortRater {
public:
    explicit AmerTransitPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitPortInput& in) const;
    double rateReserveForTerm(const AmerTransitPortInput& in) const;
    double rateExcessByClass(const AmerTransitPortInput& in) const;
    double rateBrokerageForPeril(const AmerTransitPortInput& in) const;
    double rateBrokerage(const AmerTransitPortInput& in) const;
    double rateReserveForPeril(const AmerTransitPortInput& in) const;
    double rateCommission(const AmerTransitPortInput& in) const;
    double rateReserve(const AmerTransitPortInput& in) const;
    double rateLevyByClass(const AmerTransitPortInput& in) const;
    double rateLoadingByRoute(const AmerTransitPortInput& in) const;
    double rateCommissionForTerm(const AmerTransitPortInput& in) const;
    double rateSurcharge(const AmerTransitPortInput& in) const;
    double rateLevy(const AmerTransitPortInput& in) const;
    double rateCommissionForPeril(const AmerTransitPortInput& in) const;
    double rateLoading(const AmerTransitPortInput& in) const;
    std::vector<std::string> validate(const AmerTransitPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
