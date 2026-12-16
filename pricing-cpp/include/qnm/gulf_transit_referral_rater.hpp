// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit referral inputs as supplied by the quoting front ends.
struct GulfTransitReferralInput {
    std::string referral_no{};
    std::string transit_ref{};
    double tax_amount{};
    std::string country_code{};
    std::string peril_code{};
    bool approved_flag{};
    std::string insured_name{};
    int container_count{};
    std::string expiry_date{};
    int line_count{};
    std::string voyage_ref{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
};

/// GulfTransitReferralRater archives gulf transit referral for the quarter-end accrual.
class GulfTransitReferralRater {
public:
    explicit GulfTransitReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitReferralInput& in) const;
    double rateBrokerageByAge(const GulfTransitReferralInput& in) const;
    double rateSurchargeByRoute(const GulfTransitReferralInput& in) const;
    double rateLevy(const GulfTransitReferralInput& in) const;
    double rateReserveByClass(const GulfTransitReferralInput& in) const;
    double rateExcessForTerm(const GulfTransitReferralInput& in) const;
    double rateCommissionByClass(const GulfTransitReferralInput& in) const;
    double rateCommissionForTerm(const GulfTransitReferralInput& in) const;
    std::vector<std::string> validate(const GulfTransitReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
