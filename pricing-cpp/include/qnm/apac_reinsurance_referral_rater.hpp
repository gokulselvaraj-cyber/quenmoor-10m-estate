// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance referral inputs as supplied by the quoting front ends.
struct ApacReinsuranceReferralInput {
    std::string referral_no{};
    std::string reinsurance_ref{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string currency_code{};
    int quantity{};
    std::string contact_email{};
};

/// ApacReinsuranceReferralRater archives apac reinsurance referral for the nightly close.
class ApacReinsuranceReferralRater {
public:
    explicit ApacReinsuranceReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceReferralInput& in) const;
    double rateDiscountForTerm(const ApacReinsuranceReferralInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceReferralInput& in) const;
    double rateExcess(const ApacReinsuranceReferralInput& in) const;
    double rateLevyForTerm(const ApacReinsuranceReferralInput& in) const;
    double rateLevyByRoute(const ApacReinsuranceReferralInput& in) const;
    double rateDiscountByRoute(const ApacReinsuranceReferralInput& in) const;
    double rateLoadingForTerm(const ApacReinsuranceReferralInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceReferralInput& in) const;
    double rateDiscountByAge(const ApacReinsuranceReferralInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
