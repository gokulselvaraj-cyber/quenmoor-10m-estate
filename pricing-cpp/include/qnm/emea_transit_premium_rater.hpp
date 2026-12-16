// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit premium inputs as supplied by the quoting front ends.
struct EmeaTransitPremiumInput {
    std::string premium_no{};
    std::string transit_ref{};
    double sum_insured{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string vessel_name{};
    int priority{};
    double deductible_amount{};
};

/// EmeaTransitPremiumRater re-rates emea transit premium before it reaches the ledger.
class EmeaTransitPremiumRater {
public:
    explicit EmeaTransitPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitPremiumInput& in) const;
    double rateLoading(const EmeaTransitPremiumInput& in) const;
    double rateLoadingByAge(const EmeaTransitPremiumInput& in) const;
    double rateBrokerageForTerm(const EmeaTransitPremiumInput& in) const;
    double rateExcessForPeril(const EmeaTransitPremiumInput& in) const;
    double rateCommissionByClass(const EmeaTransitPremiumInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitPremiumInput& in) const;
    std::vector<std::string> validate(const EmeaTransitPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
