// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage policy inputs as supplied by the quoting front ends.
struct ApacStoragePolicyInput {
    std::string policy_no{};
    std::string storage_ref{};
    std::string port_of_loading{};
    int priority{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string broker_ref{};
    int line_count{};
    std::string effective_date{};
    int quantity{};
    double tax_amount{};
    double gross_amount{};
    std::string vessel_name{};
    double reserve_amount{};
};

/// ApacStoragePolicyRater re-rates apac storage policy for the nightly close.
class ApacStoragePolicyRater {
public:
    explicit ApacStoragePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStoragePolicyInput& in) const;
    double rateLevyForPeril(const ApacStoragePolicyInput& in) const;
    double rateLevyForTerm(const ApacStoragePolicyInput& in) const;
    double rateDiscountForPeril(const ApacStoragePolicyInput& in) const;
    double rateSurchargeByClass(const ApacStoragePolicyInput& in) const;
    double rateReserveByRoute(const ApacStoragePolicyInput& in) const;
    std::vector<std::string> validate(const ApacStoragePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
