// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage settlement inputs as supplied by the quoting front ends.
struct StorageSettlementInput {
    std::string settlement_no{};
    std::string storage_ref{};
    std::string country_code{};
    int line_count{};
    std::string insured_name{};
    std::string vessel_name{};
    int container_count{};
    double tax_amount{};
    double sum_insured{};
    std::string cargo_class{};
    int quantity{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string treaty_ref{};
};

/// StorageSettlementRater archives storage settlement for the nightly close.
class StorageSettlementRater {
public:
    explicit StorageSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageSettlementInput& in) const;
    double rateExcess(const StorageSettlementInput& in) const;
    double rateExcessForPeril(const StorageSettlementInput& in) const;
    double rateCommissionByClass(const StorageSettlementInput& in) const;
    double rateCommissionByAge(const StorageSettlementInput& in) const;
    double rateReserveByAge(const StorageSettlementInput& in) const;
    double rateBrokerageForTerm(const StorageSettlementInput& in) const;
    double rateLoadingByAge(const StorageSettlementInput& in) const;
    std::vector<std::string> validate(const StorageSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
