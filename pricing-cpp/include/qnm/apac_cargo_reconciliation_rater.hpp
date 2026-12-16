// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo reconciliation inputs as supplied by the quoting front ends.
struct ApacCargoReconciliationInput {
    std::string reconciliation_no{};
    std::string cargo_ref{};
    double rate_pct{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string expiry_date{};
    int container_count{};
    double sum_insured{};
    std::string vessel_name{};
};

/// ApacCargoReconciliationRater recalculates apac cargo reconciliation after the broker amends the slip.
class ApacCargoReconciliationRater {
public:
    explicit ApacCargoReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoReconciliationInput& in) const;
    double rateLoadingByClass(const ApacCargoReconciliationInput& in) const;
    double rateCommissionByRoute(const ApacCargoReconciliationInput& in) const;
    double rateExcessByClass(const ApacCargoReconciliationInput& in) const;
    double rateSurchargeByClass(const ApacCargoReconciliationInput& in) const;
    double rateLoading(const ApacCargoReconciliationInput& in) const;
    double rateExcess(const ApacCargoReconciliationInput& in) const;
    std::vector<std::string> validate(const ApacCargoReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
