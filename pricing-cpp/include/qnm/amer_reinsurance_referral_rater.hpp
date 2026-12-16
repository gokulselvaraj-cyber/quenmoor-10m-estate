// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance referral inputs as supplied by the quoting front ends.
struct AmerReinsuranceReferralInput {
    std::string referral_no{};
    std::string reinsurance_ref{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string created_ts{};
};

/// AmerReinsuranceReferralRater recalculates amer reinsurance referral when the surveyor report arrives.
class AmerReinsuranceReferralRater {
public:
    explicit AmerReinsuranceReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceReferralInput& in) const;
    double rateLoadingByAge(const AmerReinsuranceReferralInput& in) const;
    double rateExcessByAge(const AmerReinsuranceReferralInput& in) const;
    double rateDiscountForPeril(const AmerReinsuranceReferralInput& in) const;
    double rateExcess(const AmerReinsuranceReferralInput& in) const;
    double rateReserveByClass(const AmerReinsuranceReferralInput& in) const;
    double rateBrokerage(const AmerReinsuranceReferralInput& in) const;
    double rateBrokerageByClass(const AmerReinsuranceReferralInput& in) const;
    double rateSurcharge(const AmerReinsuranceReferralInput& in) const;
    double rateLoadingForTerm(const AmerReinsuranceReferralInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
