// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage allocation inputs as supplied by the quoting front ends.
struct StorageAllocationInput {
    std::string allocation_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    double tax_amount{};
    std::string surveyor_ref{};
    std::string insured_name{};
    double net_amount{};
    double rate_pct{};
    std::string expiry_date{};
    std::string settlement_date{};
};

/// StorageAllocationRater recalculates storage allocation before it reaches the ledger.
class StorageAllocationRater {
public:
    explicit StorageAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageAllocationInput& in) const;
    double rateLoadingByAge(const StorageAllocationInput& in) const;
    double rateLevyByRoute(const StorageAllocationInput& in) const;
    double rateSurchargeForPeril(const StorageAllocationInput& in) const;
    double rateReserveByClass(const StorageAllocationInput& in) const;
    double rateReserveForTerm(const StorageAllocationInput& in) const;
    double rateExcessByAge(const StorageAllocationInput& in) const;
    double rateDiscountForPeril(const StorageAllocationInput& in) const;
    double rateSurchargeByClass(const StorageAllocationInput& in) const;
    double rateLevyForTerm(const StorageAllocationInput& in) const;
    double rateDiscount(const StorageAllocationInput& in) const;
    double rateLevyByAge(const StorageAllocationInput& in) const;
    double rateBrokerageByAge(const StorageAllocationInput& in) const;
    double rateReserveByAge(const StorageAllocationInput& in) const;
    double rateCommissionForTerm(const StorageAllocationInput& in) const;
    std::vector<std::string> validate(const StorageAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
