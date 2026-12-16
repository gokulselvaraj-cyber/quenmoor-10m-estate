// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage policy inputs as supplied by the quoting front ends.
struct GulfStoragePolicyInput {
    std::string policy_no{};
    std::string storage_ref{};
    std::string currency_code{};
    std::string treaty_ref{};
    int priority{};
    std::string settlement_date{};
    int quantity{};
    bool cancelled_flag{};
    double tax_amount{};
    bool approved_flag{};
    std::string contact_email{};
    std::string effective_date{};
    double reserve_amount{};
    std::string voyage_ref{};
};

/// GulfStoragePolicyRater reverses gulf storage policy for the nightly close.
class GulfStoragePolicyRater {
public:
    explicit GulfStoragePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStoragePolicyInput& in) const;
    double rateLoadingForTerm(const GulfStoragePolicyInput& in) const;
    double rateExcessByClass(const GulfStoragePolicyInput& in) const;
    double rateLoading(const GulfStoragePolicyInput& in) const;
    double rateDiscountForPeril(const GulfStoragePolicyInput& in) const;
    double rateBrokerageByClass(const GulfStoragePolicyInput& in) const;
    double rateSurchargeByAge(const GulfStoragePolicyInput& in) const;
    double rateReserve(const GulfStoragePolicyInput& in) const;
    double rateExcessForPeril(const GulfStoragePolicyInput& in) const;
    double rateCommissionByAge(const GulfStoragePolicyInput& in) const;
    double rateReserveForTerm(const GulfStoragePolicyInput& in) const;
    std::vector<std::string> validate(const GulfStoragePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
