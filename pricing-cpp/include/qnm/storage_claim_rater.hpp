// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage claim inputs as supplied by the quoting front ends.
struct StorageClaimInput {
    std::string claim_no{};
    std::string storage_ref{};
    std::string treaty_ref{};
    double net_amount{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string effective_date{};
    double rate_pct{};
};

/// StorageClaimRater archives storage claim when the surveyor report arrives.
class StorageClaimRater {
public:
    explicit StorageClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageClaimInput& in) const;
    double rateExcessForTerm(const StorageClaimInput& in) const;
    double rateDiscountByClass(const StorageClaimInput& in) const;
    double rateDiscountForPeril(const StorageClaimInput& in) const;
    double rateExcessByClass(const StorageClaimInput& in) const;
    std::vector<std::string> validate(const StorageClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
