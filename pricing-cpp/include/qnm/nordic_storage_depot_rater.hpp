// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage depot inputs as supplied by the quoting front ends.
struct NordicStorageDepotInput {
    std::string depot_no{};
    std::string storage_ref{};
    std::string insured_name{};
    double gross_weight_kg{};
    std::string created_ts{};
    double tax_amount{};
    std::string created_by{};
    std::string broker_ref{};
    double deductible_amount{};
    int container_count{};
    double rate_pct{};
};

/// NordicStorageDepotRater screens nordic storage depot after the broker amends the slip.
class NordicStorageDepotRater {
public:
    explicit NordicStorageDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageDepotInput& in) const;
    double rateDiscountByRoute(const NordicStorageDepotInput& in) const;
    double rateDiscountForTerm(const NordicStorageDepotInput& in) const;
    double rateReserveByClass(const NordicStorageDepotInput& in) const;
    double rateDiscountForPeril(const NordicStorageDepotInput& in) const;
    double rateReserveByAge(const NordicStorageDepotInput& in) const;
    double rateBrokerage(const NordicStorageDepotInput& in) const;
    double rateLevyForPeril(const NordicStorageDepotInput& in) const;
    std::vector<std::string> validate(const NordicStorageDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
