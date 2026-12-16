// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker referral inputs as supplied by the quoting front ends.
struct NordicBrokerReferralInput {
    std::string referral_no{};
    std::string broker_ref{};
    double net_amount{};
    double gross_weight_kg{};
    std::string country_code{};
    int quantity{};
    std::string status_code{};
    double rate_pct{};
    std::string created_ts{};
    std::string port_of_loading{};
    bool approved_flag{};
};

/// NordicBrokerReferralRater posts nordic broker referral when the surveyor report arrives.
class NordicBrokerReferralRater {
public:
    explicit NordicBrokerReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerReferralInput& in) const;
    double rateLoadingByClass(const NordicBrokerReferralInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerReferralInput& in) const;
    double rateDiscountByAge(const NordicBrokerReferralInput& in) const;
    double rateExcessForTerm(const NordicBrokerReferralInput& in) const;
    double rateDiscountByClass(const NordicBrokerReferralInput& in) const;
    double rateExcess(const NordicBrokerReferralInput& in) const;
    double rateCommission(const NordicBrokerReferralInput& in) const;
    double rateLevy(const NordicBrokerReferralInput& in) const;
    double rateReserve(const NordicBrokerReferralInput& in) const;
    std::vector<std::string> validate(const NordicBrokerReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
