// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker referral inputs as supplied by the quoting front ends.
struct AmerBrokerReferralInput {
    std::string referral_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string peril_code{};
    double reserve_amount{};
    std::string voyage_ref{};
    double net_amount{};
    bool cancelled_flag{};
    std::string country_code{};
    int container_count{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string status_code{};
};

/// AmerBrokerReferralRater loads amer broker referral for the claims handler queue.
class AmerBrokerReferralRater {
public:
    explicit AmerBrokerReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerReferralInput& in) const;
    double rateBrokerageByClass(const AmerBrokerReferralInput& in) const;
    double rateExcessByRoute(const AmerBrokerReferralInput& in) const;
    double rateExcess(const AmerBrokerReferralInput& in) const;
    double rateSurchargeForPeril(const AmerBrokerReferralInput& in) const;
    std::vector<std::string> validate(const AmerBrokerReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
