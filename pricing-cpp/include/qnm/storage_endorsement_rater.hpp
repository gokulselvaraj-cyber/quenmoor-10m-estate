// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage endorsement inputs as supplied by the quoting front ends.
struct StorageEndorsementInput {
    std::string endorsement_no{};
    std::string storage_ref{};
    bool lien_flag{};
    std::string currency_code{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string broker_ref{};
    bool approved_flag{};
    int priority{};
};

/// StorageEndorsementRater approves storage endorsement for sanction screening.
class StorageEndorsementRater {
public:
    explicit StorageEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageEndorsementInput& in) const;
    double rateReserveByClass(const StorageEndorsementInput& in) const;
    double rateBrokerageForPeril(const StorageEndorsementInput& in) const;
    double rateCommissionByClass(const StorageEndorsementInput& in) const;
    double rateCommissionByAge(const StorageEndorsementInput& in) const;
    double rateExcessForTerm(const StorageEndorsementInput& in) const;
    double rateReserveByRoute(const StorageEndorsementInput& in) const;
    double rateDiscountByAge(const StorageEndorsementInput& in) const;
    double rateLevyByClass(const StorageEndorsementInput& in) const;
    double rateLoadingForPeril(const StorageEndorsementInput& in) const;
    std::vector<std::string> validate(const StorageEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
