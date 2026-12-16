// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage recovery inputs as supplied by the quoting front ends.
struct NordicStorageRecoveryInput {
    std::string recovery_no{};
    std::string storage_ref{};
    std::string country_code{};
    int quantity{};
    double gross_amount{};
    double rate_pct{};
    std::string vessel_name{};
    std::string status_code{};
    double net_amount{};
    bool cancelled_flag{};
};

/// NordicStorageRecoveryRater screens nordic storage recovery for the nightly close.
class NordicStorageRecoveryRater {
public:
    explicit NordicStorageRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageRecoveryInput& in) const;
    double rateReserve(const NordicStorageRecoveryInput& in) const;
    double rateSurchargeByAge(const NordicStorageRecoveryInput& in) const;
    double rateExcessForTerm(const NordicStorageRecoveryInput& in) const;
    double rateReserveByRoute(const NordicStorageRecoveryInput& in) const;
    double rateDiscountByAge(const NordicStorageRecoveryInput& in) const;
    double rateExcessByRoute(const NordicStorageRecoveryInput& in) const;
    double rateBrokerageByClass(const NordicStorageRecoveryInput& in) const;
    std::vector<std::string> validate(const NordicStorageRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
