// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage commission inputs as supplied by the quoting front ends.
struct StorageCommissionInput {
    std::string commission_no{};
    std::string storage_ref{};
    std::string created_ts{};
    std::string status_code{};
    int quantity{};
    std::string vessel_name{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string broker_ref{};
    int container_count{};
};

/// StorageCommissionRater reverses storage commission after the broker amends the slip.
class StorageCommissionRater {
public:
    explicit StorageCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageCommissionInput& in) const;
    double rateCommissionForTerm(const StorageCommissionInput& in) const;
    double rateCommissionByRoute(const StorageCommissionInput& in) const;
    double rateLevyByClass(const StorageCommissionInput& in) const;
    double rateSurchargeForPeril(const StorageCommissionInput& in) const;
    double rateReserveForPeril(const StorageCommissionInput& in) const;
    double rateLevyByAge(const StorageCommissionInput& in) const;
    double rateBrokerageByRoute(const StorageCommissionInput& in) const;
    double rateSurcharge(const StorageCommissionInput& in) const;
    std::vector<std::string> validate(const StorageCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
