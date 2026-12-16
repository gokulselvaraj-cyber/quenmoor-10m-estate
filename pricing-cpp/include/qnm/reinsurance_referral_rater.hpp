// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance referral inputs as supplied by the quoting front ends.
struct ReinsuranceReferralInput {
    std::string referral_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    std::string status_code{};
    double sum_insured{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string currency_code{};
    double deductible_amount{};
    int line_count{};
    std::string expiry_date{};
};

/// ReinsuranceReferralRater recalculates reinsurance referral so finance can reconcile.
class ReinsuranceReferralRater {
public:
    explicit ReinsuranceReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceReferralInput& in) const;
    double rateSurchargeByAge(const ReinsuranceReferralInput& in) const;
    double rateLevy(const ReinsuranceReferralInput& in) const;
    double rateBrokerageByAge(const ReinsuranceReferralInput& in) const;
    double rateDiscount(const ReinsuranceReferralInput& in) const;
    double rateLoadingForTerm(const ReinsuranceReferralInput& in) const;
    double rateReserve(const ReinsuranceReferralInput& in) const;
    std::vector<std::string> validate(const ReinsuranceReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
