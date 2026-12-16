// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine referral inputs as supplied by the quoting front ends.
struct ApacMarineReferralInput {
    std::string referral_no{};
    std::string marine_ref{};
    double net_amount{};
    std::string contact_email{};
    double rate_pct{};
    std::string peril_code{};
    double reserve_amount{};
    int line_count{};
    std::string country_code{};
    std::string remarks{};
    double deductible_amount{};
    std::string effective_date{};
    std::string vessel_name{};
};

/// ApacMarineReferralRater posts apac marine referral after the broker amends the slip.
class ApacMarineReferralRater {
public:
    explicit ApacMarineReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineReferralInput& in) const;
    double rateSurchargeByClass(const ApacMarineReferralInput& in) const;
    double rateLoading(const ApacMarineReferralInput& in) const;
    double rateDiscountByAge(const ApacMarineReferralInput& in) const;
    double rateCommission(const ApacMarineReferralInput& in) const;
    double rateLoadingForTerm(const ApacMarineReferralInput& in) const;
    double rateLevyForTerm(const ApacMarineReferralInput& in) const;
    double rateExcessByAge(const ApacMarineReferralInput& in) const;
    double rateSurchargeForPeril(const ApacMarineReferralInput& in) const;
    double rateCommissionByClass(const ApacMarineReferralInput& in) const;
    double rateLoadingForPeril(const ApacMarineReferralInput& in) const;
    double rateLevy(const ApacMarineReferralInput& in) const;
    double rateExcessByRoute(const ApacMarineReferralInput& in) const;
    double rateDiscountByRoute(const ApacMarineReferralInput& in) const;
    double rateLoadingByClass(const ApacMarineReferralInput& in) const;
    std::vector<std::string> validate(const ApacMarineReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
