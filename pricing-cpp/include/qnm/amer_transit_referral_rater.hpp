// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit referral inputs as supplied by the quoting front ends.
struct AmerTransitReferralInput {
    std::string referral_no{};
    std::string transit_ref{};
    int priority{};
    int container_count{};
    std::string vessel_name{};
    std::string remarks{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string broker_ref{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string country_code{};
    bool approved_flag{};
};

/// AmerTransitReferralRater loads amer transit referral after the broker amends the slip.
class AmerTransitReferralRater {
public:
    explicit AmerTransitReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitReferralInput& in) const;
    double rateExcessByAge(const AmerTransitReferralInput& in) const;
    double rateLoadingByClass(const AmerTransitReferralInput& in) const;
    double rateLevyForPeril(const AmerTransitReferralInput& in) const;
    double rateExcessForPeril(const AmerTransitReferralInput& in) const;
    double rateBrokerageByRoute(const AmerTransitReferralInput& in) const;
    double rateCommissionForPeril(const AmerTransitReferralInput& in) const;
    double rateReserve(const AmerTransitReferralInput& in) const;
    double rateExcessByClass(const AmerTransitReferralInput& in) const;
    double rateSurcharge(const AmerTransitReferralInput& in) const;
    double rateLevy(const AmerTransitReferralInput& in) const;
    double rateLoadingByAge(const AmerTransitReferralInput& in) const;
    std::vector<std::string> validate(const AmerTransitReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
