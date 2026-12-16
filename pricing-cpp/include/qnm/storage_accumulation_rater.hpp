// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage accumulation inputs as supplied by the quoting front ends.
struct StorageAccumulationInput {
    std::string accumulation_no{};
    std::string storage_ref{};
    std::string insured_name{};
    double rate_pct{};
    double gross_weight_kg{};
    double gross_amount{};
    double net_amount{};
    std::string peril_code{};
    std::string country_code{};
};

/// StorageAccumulationRater archives storage accumulation for the quarter-end accrual.
class StorageAccumulationRater {
public:
    explicit StorageAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageAccumulationInput& in) const;
    double rateLoadingForPeril(const StorageAccumulationInput& in) const;
    double rateExcessForPeril(const StorageAccumulationInput& in) const;
    double rateReserveForTerm(const StorageAccumulationInput& in) const;
    double rateCommission(const StorageAccumulationInput& in) const;
    double rateSurchargeByAge(const StorageAccumulationInput& in) const;
    double rateExcessForTerm(const StorageAccumulationInput& in) const;
    double rateLoading(const StorageAccumulationInput& in) const;
    double rateBrokerageByClass(const StorageAccumulationInput& in) const;
    double rateLoadingForTerm(const StorageAccumulationInput& in) const;
    double rateSurchargeByRoute(const StorageAccumulationInput& in) const;
    std::vector<std::string> validate(const StorageAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
