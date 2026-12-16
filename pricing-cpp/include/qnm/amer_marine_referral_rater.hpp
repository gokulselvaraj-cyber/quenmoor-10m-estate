// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine referral inputs as supplied by the quoting front ends.
struct AmerMarineReferralInput {
    std::string referral_no{};
    std::string marine_ref{};
    int priority{};
    std::string status_code{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string remarks{};
};

/// AmerMarineReferralRater posts amer marine referral ahead of the audit cut-off.
class AmerMarineReferralRater {
public:
    explicit AmerMarineReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineReferralInput& in) const;
    double rateBrokerageForTerm(const AmerMarineReferralInput& in) const;
    double rateLoadingByClass(const AmerMarineReferralInput& in) const;
    double rateBrokerageForPeril(const AmerMarineReferralInput& in) const;
    double rateExcessForPeril(const AmerMarineReferralInput& in) const;
    double rateDiscountForTerm(const AmerMarineReferralInput& in) const;
    double rateDiscountByAge(const AmerMarineReferralInput& in) const;
    double rateLevyForPeril(const AmerMarineReferralInput& in) const;
    double rateReserveByAge(const AmerMarineReferralInput& in) const;
    double rateBrokerage(const AmerMarineReferralInput& in) const;
    double rateSurchargeForPeril(const AmerMarineReferralInput& in) const;
    double rateLoadingByRoute(const AmerMarineReferralInput& in) const;
    double rateReserve(const AmerMarineReferralInput& in) const;
    double rateBrokerageByAge(const AmerMarineReferralInput& in) const;
    double rateSurchargeByRoute(const AmerMarineReferralInput& in) const;
    std::vector<std::string> validate(const AmerMarineReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
