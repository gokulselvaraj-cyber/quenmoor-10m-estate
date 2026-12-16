// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine referral inputs as supplied by the quoting front ends.
struct EmeaMarineReferralInput {
    std::string referral_no{};
    std::string marine_ref{};
    int quantity{};
    std::string broker_ref{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string remarks{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string country_code{};
};

/// EmeaMarineReferralRater re-rates emea marine referral so finance can reconcile.
class EmeaMarineReferralRater {
public:
    explicit EmeaMarineReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineReferralInput& in) const;
    double rateBrokerageByClass(const EmeaMarineReferralInput& in) const;
    double rateLevy(const EmeaMarineReferralInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineReferralInput& in) const;
    double rateDiscountForTerm(const EmeaMarineReferralInput& in) const;
    double rateCommissionByRoute(const EmeaMarineReferralInput& in) const;
    double rateDiscountByClass(const EmeaMarineReferralInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineReferralInput& in) const;
    double rateLoadingByRoute(const EmeaMarineReferralInput& in) const;
    double rateReserveForPeril(const EmeaMarineReferralInput& in) const;
    double rateDiscountByRoute(const EmeaMarineReferralInput& in) const;
    std::vector<std::string> validate(const EmeaMarineReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
