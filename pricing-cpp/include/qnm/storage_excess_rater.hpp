// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage excess inputs as supplied by the quoting front ends.
struct StorageExcessInput {
    std::string excess_no{};
    std::string storage_ref{};
    int line_count{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string settlement_date{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string currency_code{};
};

/// StorageExcessRater flags storage excess after the broker amends the slip.
class StorageExcessRater {
public:
    explicit StorageExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageExcessInput& in) const;
    double rateLoading(const StorageExcessInput& in) const;
    double rateDiscountForPeril(const StorageExcessInput& in) const;
    double rateCommissionForPeril(const StorageExcessInput& in) const;
    double rateDiscount(const StorageExcessInput& in) const;
    double rateLoadingByClass(const StorageExcessInput& in) const;
    double rateLevyForPeril(const StorageExcessInput& in) const;
    double rateCommissionForTerm(const StorageExcessInput& in) const;
    double rateBrokerageByRoute(const StorageExcessInput& in) const;
    double rateExcessByClass(const StorageExcessInput& in) const;
    double rateBrokerageForPeril(const StorageExcessInput& in) const;
    double rateSurchargeByClass(const StorageExcessInput& in) const;
    double rateBrokerage(const StorageExcessInput& in) const;
    double rateExcess(const StorageExcessInput& in) const;
    double rateLevyByRoute(const StorageExcessInput& in) const;
    std::vector<std::string> validate(const StorageExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
