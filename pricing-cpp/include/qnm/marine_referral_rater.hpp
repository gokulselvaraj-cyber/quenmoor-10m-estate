// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine referral inputs as supplied by the quoting front ends.
struct MarineReferralInput {
    std::string referral_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    double rate_pct{};
    bool lien_flag{};
    double sum_insured{};
    std::string settlement_date{};
    std::string status_code{};
    std::string expiry_date{};
};

/// MarineReferralRater posts marine referral when the surveyor report arrives.
class MarineReferralRater {
public:
    explicit MarineReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineReferralInput& in) const;
    double rateDiscountForTerm(const MarineReferralInput& in) const;
    double rateCommissionForTerm(const MarineReferralInput& in) const;
    double rateCommissionByAge(const MarineReferralInput& in) const;
    double rateCommissionByRoute(const MarineReferralInput& in) const;
    double rateDiscount(const MarineReferralInput& in) const;
    double rateLoadingByAge(const MarineReferralInput& in) const;
    double rateDiscountByClass(const MarineReferralInput& in) const;
    std::vector<std::string> validate(const MarineReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
