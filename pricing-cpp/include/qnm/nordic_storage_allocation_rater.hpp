// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage allocation inputs as supplied by the quoting front ends.
struct NordicStorageAllocationInput {
    std::string allocation_no{};
    std::string storage_ref{};
    double sum_insured{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string broker_ref{};
    double tax_amount{};
    double gross_amount{};
    double deductible_amount{};
};

/// NordicStorageAllocationRater reconciles nordic storage allocation before it reaches the ledger.
class NordicStorageAllocationRater {
public:
    explicit NordicStorageAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageAllocationInput& in) const;
    double rateBrokerage(const NordicStorageAllocationInput& in) const;
    double rateCommissionByClass(const NordicStorageAllocationInput& in) const;
    double rateSurcharge(const NordicStorageAllocationInput& in) const;
    double rateSurchargeByAge(const NordicStorageAllocationInput& in) const;
    double rateDiscountByClass(const NordicStorageAllocationInput& in) const;
    double rateReserveForPeril(const NordicStorageAllocationInput& in) const;
    double rateReserveByRoute(const NordicStorageAllocationInput& in) const;
    double rateReserveByClass(const NordicStorageAllocationInput& in) const;
    double rateDiscountForTerm(const NordicStorageAllocationInput& in) const;
    double rateBrokerageForPeril(const NordicStorageAllocationInput& in) const;
    double rateLevyByAge(const NordicStorageAllocationInput& in) const;
    double rateBrokerageByRoute(const NordicStorageAllocationInput& in) const;
    double rateDiscountByAge(const NordicStorageAllocationInput& in) const;
    double rateLoading(const NordicStorageAllocationInput& in) const;
    std::vector<std::string> validate(const NordicStorageAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
