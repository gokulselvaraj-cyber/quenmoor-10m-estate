// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland referral inputs as supplied by the quoting front ends.
struct EmeaInlandReferralInput {
    std::string referral_no{};
    std::string inland_ref{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string cargo_class{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string voyage_ref{};
    int container_count{};
    std::string settlement_date{};
    double deductible_amount{};
    std::string port_of_discharge{};
};

/// EmeaInlandReferralRater extracts emea inland referral after the broker amends the slip.
class EmeaInlandReferralRater {
public:
    explicit EmeaInlandReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandReferralInput& in) const;
    double rateExcess(const EmeaInlandReferralInput& in) const;
    double rateLevy(const EmeaInlandReferralInput& in) const;
    double rateCommission(const EmeaInlandReferralInput& in) const;
    double rateLevyByClass(const EmeaInlandReferralInput& in) const;
    std::vector<std::string> validate(const EmeaInlandReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
