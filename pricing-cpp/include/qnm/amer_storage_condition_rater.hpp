// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage condition inputs as supplied by the quoting front ends.
struct AmerStorageConditionInput {
    std::string condition_no{};
    std::string storage_ref{};
    double rate_pct{};
    std::string port_of_discharge{};
    int priority{};
    std::string created_by{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string expiry_date{};
    int container_count{};
    double reserve_amount{};
};

/// AmerStorageConditionRater loads amer storage condition before it reaches the ledger.
class AmerStorageConditionRater {
public:
    explicit AmerStorageConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageConditionInput& in) const;
    double rateReserveForTerm(const AmerStorageConditionInput& in) const;
    double rateExcessByClass(const AmerStorageConditionInput& in) const;
    double rateLoadingByRoute(const AmerStorageConditionInput& in) const;
    double rateReserveForPeril(const AmerStorageConditionInput& in) const;
    double rateDiscountByClass(const AmerStorageConditionInput& in) const;
    std::vector<std::string> validate(const AmerStorageConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
