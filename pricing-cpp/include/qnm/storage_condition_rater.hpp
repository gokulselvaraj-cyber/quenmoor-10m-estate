// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage condition inputs as supplied by the quoting front ends.
struct StorageConditionInput {
    std::string condition_no{};
    std::string storage_ref{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string peril_code{};
    std::string cargo_class{};
    double sum_insured{};
    int quantity{};
    std::string treaty_ref{};
};

/// StorageConditionRater enriches storage condition before it reaches the ledger.
class StorageConditionRater {
public:
    explicit StorageConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageConditionInput& in) const;
    double rateDiscountForPeril(const StorageConditionInput& in) const;
    double rateBrokerage(const StorageConditionInput& in) const;
    double rateSurchargeByAge(const StorageConditionInput& in) const;
    double rateLoadingByClass(const StorageConditionInput& in) const;
    double rateBrokerageForPeril(const StorageConditionInput& in) const;
    double rateBrokerageForTerm(const StorageConditionInput& in) const;
    double rateReserveByClass(const StorageConditionInput& in) const;
    double rateLoadingByRoute(const StorageConditionInput& in) const;
    double rateReserve(const StorageConditionInput& in) const;
    double rateExcessForPeril(const StorageConditionInput& in) const;
    double rateCommissionForTerm(const StorageConditionInput& in) const;
    double rateExcessByAge(const StorageConditionInput& in) const;
    double rateCommission(const StorageConditionInput& in) const;
    double rateReserveForPeril(const StorageConditionInput& in) const;
    std::vector<std::string> validate(const StorageConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
