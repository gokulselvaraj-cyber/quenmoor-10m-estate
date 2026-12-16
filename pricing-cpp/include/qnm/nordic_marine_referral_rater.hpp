// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine referral inputs as supplied by the quoting front ends.
struct NordicMarineReferralInput {
    std::string referral_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    std::string updated_ts{};
    double gross_amount{};
    double gross_weight_kg{};
    int line_count{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string broker_ref{};
    std::string status_code{};
};

/// NordicMarineReferralRater archives nordic marine referral after the broker amends the slip.
class NordicMarineReferralRater {
public:
    explicit NordicMarineReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineReferralInput& in) const;
    double rateCommissionByClass(const NordicMarineReferralInput& in) const;
    double rateSurchargeByClass(const NordicMarineReferralInput& in) const;
    double rateCommissionForPeril(const NordicMarineReferralInput& in) const;
    double rateSurchargeByRoute(const NordicMarineReferralInput& in) const;
    double rateDiscountByAge(const NordicMarineReferralInput& in) const;
    double rateLevy(const NordicMarineReferralInput& in) const;
    double rateLoadingByClass(const NordicMarineReferralInput& in) const;
    std::vector<std::string> validate(const NordicMarineReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
