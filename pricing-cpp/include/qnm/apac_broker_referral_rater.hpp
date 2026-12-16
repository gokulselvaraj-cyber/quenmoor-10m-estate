// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker referral inputs as supplied by the quoting front ends.
struct ApacBrokerReferralInput {
    std::string referral_no{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string updated_ts{};
    double gross_amount{};
    double net_amount{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
};

/// ApacBrokerReferralRater allocates apac broker referral for the nightly close.
class ApacBrokerReferralRater {
public:
    explicit ApacBrokerReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerReferralInput& in) const;
    double rateReserveForPeril(const ApacBrokerReferralInput& in) const;
    double rateBrokerageByClass(const ApacBrokerReferralInput& in) const;
    double rateExcessByAge(const ApacBrokerReferralInput& in) const;
    double rateSurcharge(const ApacBrokerReferralInput& in) const;
    double rateDiscountForTerm(const ApacBrokerReferralInput& in) const;
    double rateSurchargeForPeril(const ApacBrokerReferralInput& in) const;
    double rateLoadingForPeril(const ApacBrokerReferralInput& in) const;
    double rateReserveForTerm(const ApacBrokerReferralInput& in) const;
    double rateSurchargeByClass(const ApacBrokerReferralInput& in) const;
    double rateExcessByClass(const ApacBrokerReferralInput& in) const;
    double rateExcess(const ApacBrokerReferralInput& in) const;
    double rateReserveByAge(const ApacBrokerReferralInput& in) const;
    double rateLevyByAge(const ApacBrokerReferralInput& in) const;
    std::vector<std::string> validate(const ApacBrokerReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
