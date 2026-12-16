// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit referral inputs as supplied by the quoting front ends.
struct TransitReferralInput {
    std::string referral_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    std::string insured_name{};
    int line_count{};
    std::string settlement_date{};
    std::string currency_code{};
    bool lien_flag{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string voyage_ref{};
    int priority{};
    std::string country_code{};
};

/// TransitReferralRater allocates transit referral after the broker amends the slip.
class TransitReferralRater {
public:
    explicit TransitReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitReferralInput& in) const;
    double rateCommissionByAge(const TransitReferralInput& in) const;
    double rateReserveForTerm(const TransitReferralInput& in) const;
    double rateLevy(const TransitReferralInput& in) const;
    double rateLevyByRoute(const TransitReferralInput& in) const;
    double rateCommissionByClass(const TransitReferralInput& in) const;
    double rateLevyForPeril(const TransitReferralInput& in) const;
    double rateSurchargeByClass(const TransitReferralInput& in) const;
    double rateCommissionForTerm(const TransitReferralInput& in) const;
    double rateLevyForTerm(const TransitReferralInput& in) const;
    double rateReserve(const TransitReferralInput& in) const;
    double rateDiscountByClass(const TransitReferralInput& in) const;
    std::vector<std::string> validate(const TransitReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
