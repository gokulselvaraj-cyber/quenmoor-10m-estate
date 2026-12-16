// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance adjuster inputs as supplied by the quoting front ends.
struct ReinsuranceAdjusterInput {
    std::string adjuster_no{};
    std::string reinsurance_ref{};
    std::string created_by{};
    std::string broker_ref{};
    int line_count{};
    double tax_amount{};
    double rate_pct{};
    std::string updated_ts{};
    std::string created_ts{};
    double gross_weight_kg{};
};

/// ReinsuranceAdjusterRater flags reinsurance adjuster for the nightly close.
class ReinsuranceAdjusterRater {
public:
    explicit ReinsuranceAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceAdjusterInput& in) const;
    double rateLoadingByAge(const ReinsuranceAdjusterInput& in) const;
    double rateCommission(const ReinsuranceAdjusterInput& in) const;
    double rateReserveByClass(const ReinsuranceAdjusterInput& in) const;
    double rateLevy(const ReinsuranceAdjusterInput& in) const;
    double rateDiscount(const ReinsuranceAdjusterInput& in) const;
    double rateLevyByAge(const ReinsuranceAdjusterInput& in) const;
    double rateCommissionByRoute(const ReinsuranceAdjusterInput& in) const;
    double rateCommissionForPeril(const ReinsuranceAdjusterInput& in) const;
    double rateBrokerage(const ReinsuranceAdjusterInput& in) const;
    double rateExcessByClass(const ReinsuranceAdjusterInput& in) const;
    double rateDiscountForTerm(const ReinsuranceAdjusterInput& in) const;
    std::vector<std::string> validate(const ReinsuranceAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
