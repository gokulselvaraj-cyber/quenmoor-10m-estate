// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability referral inputs as supplied by the quoting front ends.
struct ApacLiabilityReferralInput {
    std::string referral_no{};
    std::string liability_ref{};
    std::string country_code{};
    std::string currency_code{};
    double net_amount{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string status_code{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string effective_date{};
};

/// ApacLiabilityReferralRater archives apac liability referral when the vessel changes flag.
class ApacLiabilityReferralRater {
public:
    explicit ApacLiabilityReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityReferralInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilityReferralInput& in) const;
    double rateBrokerageForTerm(const ApacLiabilityReferralInput& in) const;
    double rateReserveByClass(const ApacLiabilityReferralInput& in) const;
    double rateExcessByAge(const ApacLiabilityReferralInput& in) const;
    double rateLevyForPeril(const ApacLiabilityReferralInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
