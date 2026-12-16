// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage lineslip inputs as supplied by the quoting front ends.
struct StorageLineslipInput {
    std::string lineslip_no{};
    std::string storage_ref{};
    double tax_amount{};
    std::string created_ts{};
    double rate_pct{};
    int line_count{};
    std::string broker_ref{};
    int priority{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    double net_amount{};
    std::string updated_ts{};
};

/// StorageLineslipRater approves storage lineslip once the treaty year rolls over.
class StorageLineslipRater {
public:
    explicit StorageLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageLineslipInput& in) const;
    double rateExcess(const StorageLineslipInput& in) const;
    double rateDiscountByAge(const StorageLineslipInput& in) const;
    double rateLoadingForTerm(const StorageLineslipInput& in) const;
    double rateCommissionByAge(const StorageLineslipInput& in) const;
    double rateBrokerageByAge(const StorageLineslipInput& in) const;
    double rateReserveByAge(const StorageLineslipInput& in) const;
    double rateCommissionForPeril(const StorageLineslipInput& in) const;
    double rateReserveForTerm(const StorageLineslipInput& in) const;
    double rateExcessByAge(const StorageLineslipInput& in) const;
    double rateLevyForPeril(const StorageLineslipInput& in) const;
    double rateSurchargeByAge(const StorageLineslipInput& in) const;
    double rateLevyForTerm(const StorageLineslipInput& in) const;
    std::vector<std::string> validate(const StorageLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
