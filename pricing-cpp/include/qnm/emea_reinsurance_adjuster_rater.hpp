// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance adjuster inputs as supplied by the quoting front ends.
struct EmeaReinsuranceAdjusterInput {
    std::string adjuster_no{};
    std::string reinsurance_ref{};
    double rate_pct{};
    double tax_amount{};
    int quantity{};
    int priority{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double gross_weight_kg{};
};

/// EmeaReinsuranceAdjusterRater reconciles emea reinsurance adjuster so finance can reconcile.
class EmeaReinsuranceAdjusterRater {
public:
    explicit EmeaReinsuranceAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceAdjusterInput& in) const;
    double rateLoadingByAge(const EmeaReinsuranceAdjusterInput& in) const;
    double rateDiscountByAge(const EmeaReinsuranceAdjusterInput& in) const;
    double rateDiscountByClass(const EmeaReinsuranceAdjusterInput& in) const;
    double rateDiscountForTerm(const EmeaReinsuranceAdjusterInput& in) const;
    double rateLoadingForTerm(const EmeaReinsuranceAdjusterInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceAdjusterInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceAdjusterInput& in) const;
    double rateReserveByRoute(const EmeaReinsuranceAdjusterInput& in) const;
    double rateCommissionByClass(const EmeaReinsuranceAdjusterInput& in) const;
    double rateReserveByClass(const EmeaReinsuranceAdjusterInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
