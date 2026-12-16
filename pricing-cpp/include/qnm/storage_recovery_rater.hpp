// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage recovery inputs as supplied by the quoting front ends.
struct StorageRecoveryInput {
    std::string recovery_no{};
    std::string storage_ref{};
    std::string treaty_ref{};
    double gross_amount{};
    std::string country_code{};
    std::string port_of_discharge{};
    int container_count{};
    bool approved_flag{};
    std::string effective_date{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string created_by{};
};

/// StorageRecoveryRater validates storage recovery for the nightly close.
class StorageRecoveryRater {
public:
    explicit StorageRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageRecoveryInput& in) const;
    double rateSurchargeByAge(const StorageRecoveryInput& in) const;
    double rateReserveByClass(const StorageRecoveryInput& in) const;
    double rateBrokerageForPeril(const StorageRecoveryInput& in) const;
    double rateCommissionForPeril(const StorageRecoveryInput& in) const;
    double rateExcessForPeril(const StorageRecoveryInput& in) const;
    double rateDiscount(const StorageRecoveryInput& in) const;
    std::vector<std::string> validate(const StorageRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
