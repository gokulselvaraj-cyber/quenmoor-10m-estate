// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland referral inputs as supplied by the quoting front ends.
struct AmerInlandReferralInput {
    std::string referral_no{};
    std::string inland_ref{};
    bool approved_flag{};
    double gross_weight_kg{};
    int container_count{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string insured_name{};
    std::string settlement_date{};
    std::string expiry_date{};
    int priority{};
    double rate_pct{};
};

/// AmerInlandReferralRater enriches amer inland referral when the vessel changes flag.
class AmerInlandReferralRater {
public:
    explicit AmerInlandReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandReferralInput& in) const;
    double rateLoadingByRoute(const AmerInlandReferralInput& in) const;
    double rateExcessByRoute(const AmerInlandReferralInput& in) const;
    double rateDiscount(const AmerInlandReferralInput& in) const;
    double rateCommissionByClass(const AmerInlandReferralInput& in) const;
    double rateBrokerage(const AmerInlandReferralInput& in) const;
    double rateDiscountForPeril(const AmerInlandReferralInput& in) const;
    double rateCommission(const AmerInlandReferralInput& in) const;
    double rateExcessForTerm(const AmerInlandReferralInput& in) const;
    double rateCommissionByAge(const AmerInlandReferralInput& in) const;
    std::vector<std::string> validate(const AmerInlandReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
