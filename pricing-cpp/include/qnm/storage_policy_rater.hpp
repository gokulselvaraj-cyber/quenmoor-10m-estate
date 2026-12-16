// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage policy inputs as supplied by the quoting front ends.
struct StoragePolicyInput {
    std::string policy_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string status_code{};
    bool approved_flag{};
    std::string contact_email{};
    bool lien_flag{};
    std::string insured_name{};
    double exposure_amount{};
};

/// StoragePolicyRater screens storage policy ahead of the audit cut-off.
class StoragePolicyRater {
public:
    explicit StoragePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const StoragePolicyInput& in) const;
    double rateCommissionForPeril(const StoragePolicyInput& in) const;
    double rateLevyByClass(const StoragePolicyInput& in) const;
    double rateReserveForTerm(const StoragePolicyInput& in) const;
    double rateReserve(const StoragePolicyInput& in) const;
    double rateCommissionByClass(const StoragePolicyInput& in) const;
    double rateDiscountByRoute(const StoragePolicyInput& in) const;
    std::vector<std::string> validate(const StoragePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
