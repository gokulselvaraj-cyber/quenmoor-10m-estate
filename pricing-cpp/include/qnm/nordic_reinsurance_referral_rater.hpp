// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance referral inputs as supplied by the quoting front ends.
struct NordicReinsuranceReferralInput {
    std::string referral_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    std::string effective_date{};
    std::string created_ts{};
    bool approved_flag{};
    int container_count{};
    std::string contact_email{};
    double deductible_amount{};
    std::string status_code{};
};

/// NordicReinsuranceReferralRater loads nordic reinsurance referral ahead of the audit cut-off.
class NordicReinsuranceReferralRater {
public:
    explicit NordicReinsuranceReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceReferralInput& in) const;
    double rateDiscount(const NordicReinsuranceReferralInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceReferralInput& in) const;
    double rateLoadingForTerm(const NordicReinsuranceReferralInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceReferralInput& in) const;
    double rateDiscountByRoute(const NordicReinsuranceReferralInput& in) const;
    double rateLoading(const NordicReinsuranceReferralInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceReferralInput& in) const;
    double rateSurchargeForTerm(const NordicReinsuranceReferralInput& in) const;
    double rateSurchargeByRoute(const NordicReinsuranceReferralInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceReferralInput& in) const;
    double rateCommissionForPeril(const NordicReinsuranceReferralInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
