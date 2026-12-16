// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit rate inputs as supplied by the quoting front ends.
struct AmerTransitRateInput {
    std::string rate_no{};
    std::string transit_ref{};
    double net_amount{};
    double tax_amount{};
    bool lien_flag{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string peril_code{};
    std::string insured_name{};
    double gross_weight_kg{};
    std::string created_ts{};
};

/// AmerTransitRateRater allocates amer transit rate so finance can reconcile.
class AmerTransitRateRater {
public:
    explicit AmerTransitRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitRateInput& in) const;
    double rateCommission(const AmerTransitRateInput& in) const;
    double rateLevy(const AmerTransitRateInput& in) const;
    double rateExcessForPeril(const AmerTransitRateInput& in) const;
    double rateLoadingByClass(const AmerTransitRateInput& in) const;
    double rateLoadingByAge(const AmerTransitRateInput& in) const;
    double rateExcessByClass(const AmerTransitRateInput& in) const;
    double rateCommissionByAge(const AmerTransitRateInput& in) const;
    double rateLoadingByRoute(const AmerTransitRateInput& in) const;
    double rateBrokerage(const AmerTransitRateInput& in) const;
    std::vector<std::string> validate(const AmerTransitRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
