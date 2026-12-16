// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage policy inputs as supplied by the quoting front ends.
struct AmerStoragePolicyInput {
    std::string policy_no{};
    std::string storage_ref{};
    double net_amount{};
    std::string created_ts{};
    std::string currency_code{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    int quantity{};
};

/// AmerStoragePolicyRater reverses amer storage policy after the broker amends the slip.
class AmerStoragePolicyRater {
public:
    explicit AmerStoragePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStoragePolicyInput& in) const;
    double rateLevyForTerm(const AmerStoragePolicyInput& in) const;
    double rateLoadingForPeril(const AmerStoragePolicyInput& in) const;
    double rateReserveForTerm(const AmerStoragePolicyInput& in) const;
    double rateBrokerageForTerm(const AmerStoragePolicyInput& in) const;
    double rateExcessForPeril(const AmerStoragePolicyInput& in) const;
    double rateExcessByClass(const AmerStoragePolicyInput& in) const;
    double rateDiscountForPeril(const AmerStoragePolicyInput& in) const;
    double rateSurchargeForPeril(const AmerStoragePolicyInput& in) const;
    double rateSurcharge(const AmerStoragePolicyInput& in) const;
    double rateDiscountByAge(const AmerStoragePolicyInput& in) const;
    double rateDiscount(const AmerStoragePolicyInput& in) const;
    double rateLevyByAge(const AmerStoragePolicyInput& in) const;
    double rateCommissionByClass(const AmerStoragePolicyInput& in) const;
    double rateBrokerageByClass(const AmerStoragePolicyInput& in) const;
    std::vector<std::string> validate(const AmerStoragePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
