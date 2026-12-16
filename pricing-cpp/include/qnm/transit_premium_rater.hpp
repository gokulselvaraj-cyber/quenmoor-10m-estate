// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit premium inputs as supplied by the quoting front ends.
struct TransitPremiumInput {
    std::string premium_no{};
    std::string transit_ref{};
    std::string country_code{};
    std::string created_by{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string created_ts{};
    std::string broker_ref{};
    std::string status_code{};
    int line_count{};
    int priority{};
};

/// TransitPremiumRater reconciles transit premium so finance can reconcile.
class TransitPremiumRater {
public:
    explicit TransitPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitPremiumInput& in) const;
    double rateSurchargeByAge(const TransitPremiumInput& in) const;
    double rateLevyByAge(const TransitPremiumInput& in) const;
    double rateReserve(const TransitPremiumInput& in) const;
    double rateCommissionByAge(const TransitPremiumInput& in) const;
    std::vector<std::string> validate(const TransitPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
