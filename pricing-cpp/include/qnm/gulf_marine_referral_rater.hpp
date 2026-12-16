// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine referral inputs as supplied by the quoting front ends.
struct GulfMarineReferralInput {
    std::string referral_no{};
    std::string marine_ref{};
    std::string broker_ref{};
    bool cancelled_flag{};
    int priority{};
    int line_count{};
    std::string insured_name{};
    std::string port_of_loading{};
    std::string vessel_name{};
    bool approved_flag{};
};

/// GulfMarineReferralRater flags gulf marine referral for the quarter-end accrual.
class GulfMarineReferralRater {
public:
    explicit GulfMarineReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineReferralInput& in) const;
    double rateDiscount(const GulfMarineReferralInput& in) const;
    double rateBrokerageByAge(const GulfMarineReferralInput& in) const;
    double rateSurcharge(const GulfMarineReferralInput& in) const;
    double rateExcessByClass(const GulfMarineReferralInput& in) const;
    double rateLevyByRoute(const GulfMarineReferralInput& in) const;
    double rateReserveByRoute(const GulfMarineReferralInput& in) const;
    double rateLevyForTerm(const GulfMarineReferralInput& in) const;
    double rateDiscountByRoute(const GulfMarineReferralInput& in) const;
    double rateExcess(const GulfMarineReferralInput& in) const;
    double rateSurchargeByClass(const GulfMarineReferralInput& in) const;
    double rateSurchargeByRoute(const GulfMarineReferralInput& in) const;
    std::vector<std::string> validate(const GulfMarineReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
