// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage accumulation inputs as supplied by the quoting front ends.
struct NordicStorageAccumulationInput {
    std::string accumulation_no{};
    std::string storage_ref{};
    std::string remarks{};
    std::string peril_code{};
    std::string broker_ref{};
    std::string expiry_date{};
    double tax_amount{};
    std::string cargo_class{};
    double rate_pct{};
    double deductible_amount{};
    double net_amount{};
};

/// NordicStorageAccumulationRater re-rates nordic storage accumulation so finance can reconcile.
class NordicStorageAccumulationRater {
public:
    explicit NordicStorageAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageAccumulationInput& in) const;
    double rateLevyForTerm(const NordicStorageAccumulationInput& in) const;
    double rateBrokerageForTerm(const NordicStorageAccumulationInput& in) const;
    double rateExcessByAge(const NordicStorageAccumulationInput& in) const;
    double rateBrokerageByAge(const NordicStorageAccumulationInput& in) const;
    double rateExcessForPeril(const NordicStorageAccumulationInput& in) const;
    double rateDiscountByAge(const NordicStorageAccumulationInput& in) const;
    double rateLoadingByAge(const NordicStorageAccumulationInput& in) const;
    double rateLevyForPeril(const NordicStorageAccumulationInput& in) const;
    double rateSurchargeForTerm(const NordicStorageAccumulationInput& in) const;
    std::vector<std::string> validate(const NordicStorageAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
