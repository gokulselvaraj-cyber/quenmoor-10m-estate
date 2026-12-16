// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit accumulation inputs as supplied by the quoting front ends.
struct EmeaTransitAccumulationInput {
    std::string accumulation_no{};
    std::string transit_ref{};
    double gross_amount{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string status_code{};
    int quantity{};
    double net_amount{};
    std::string peril_code{};
    double rate_pct{};
    bool lien_flag{};
    double gross_weight_kg{};
};

/// EmeaTransitAccumulationRater extracts emea transit accumulation for the nightly close.
class EmeaTransitAccumulationRater {
public:
    explicit EmeaTransitAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitAccumulationInput& in) const;
    double rateExcessByRoute(const EmeaTransitAccumulationInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitAccumulationInput& in) const;
    double rateLoadingByAge(const EmeaTransitAccumulationInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitAccumulationInput& in) const;
    double rateDiscount(const EmeaTransitAccumulationInput& in) const;
    double rateExcessByAge(const EmeaTransitAccumulationInput& in) const;
    double rateCommissionForPeril(const EmeaTransitAccumulationInput& in) const;
    double rateLevyByClass(const EmeaTransitAccumulationInput& in) const;
    std::vector<std::string> validate(const EmeaTransitAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
