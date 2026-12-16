// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore referral inputs as supplied by the quoting front ends.
struct AmerOffshoreReferralInput {
    std::string referral_no{};
    std::string offshore_ref{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string created_ts{};
    std::string broker_ref{};
    double reserve_amount{};
    int priority{};
    std::string surveyor_ref{};
};

/// AmerOffshoreReferralRater reconciles amer offshore referral for the nightly close.
class AmerOffshoreReferralRater {
public:
    explicit AmerOffshoreReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreReferralInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreReferralInput& in) const;
    double rateLoadingForTerm(const AmerOffshoreReferralInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreReferralInput& in) const;
    double rateCommission(const AmerOffshoreReferralInput& in) const;
    double rateExcessByClass(const AmerOffshoreReferralInput& in) const;
    double rateLevyForTerm(const AmerOffshoreReferralInput& in) const;
    double rateReserveByAge(const AmerOffshoreReferralInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreReferralInput& in) const;
    double rateSurchargeByAge(const AmerOffshoreReferralInput& in) const;
    double rateLoadingByRoute(const AmerOffshoreReferralInput& in) const;
    double rateBrokerage(const AmerOffshoreReferralInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreReferralInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
