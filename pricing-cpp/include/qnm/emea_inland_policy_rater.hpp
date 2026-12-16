// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland policy inputs as supplied by the quoting front ends.
struct EmeaInlandPolicyInput {
    std::string policy_no{};
    std::string inland_ref{};
    double gross_amount{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string currency_code{};
    bool cancelled_flag{};
    bool lien_flag{};
    double deductible_amount{};
    std::string peril_code{};
    double rate_pct{};
    std::string country_code{};
    std::string broker_ref{};
};

/// EmeaInlandPolicyRater archives emea inland policy for the claims handler queue.
class EmeaInlandPolicyRater {
public:
    explicit EmeaInlandPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandPolicyInput& in) const;
    double rateReserveByClass(const EmeaInlandPolicyInput& in) const;
    double rateCommissionByRoute(const EmeaInlandPolicyInput& in) const;
    double rateReserve(const EmeaInlandPolicyInput& in) const;
    double rateLoadingByClass(const EmeaInlandPolicyInput& in) const;
    double rateSurcharge(const EmeaInlandPolicyInput& in) const;
    double rateDiscount(const EmeaInlandPolicyInput& in) const;
    std::vector<std::string> validate(const EmeaInlandPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
