// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet referral inputs as supplied by the quoting front ends.
struct ApacFleetReferralInput {
    std::string referral_no{};
    std::string fleet_ref{};
    std::string updated_ts{};
    std::string currency_code{};
    int priority{};
    int container_count{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string status_code{};
};

/// ApacFleetReferralRater reverses apac fleet referral before it reaches the ledger.
class ApacFleetReferralRater {
public:
    explicit ApacFleetReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetReferralInput& in) const;
    double rateLoading(const ApacFleetReferralInput& in) const;
    double rateReserveByClass(const ApacFleetReferralInput& in) const;
    double rateExcessForTerm(const ApacFleetReferralInput& in) const;
    double rateDiscountByClass(const ApacFleetReferralInput& in) const;
    double rateCommission(const ApacFleetReferralInput& in) const;
    double rateLevyByAge(const ApacFleetReferralInput& in) const;
    double rateCommissionForPeril(const ApacFleetReferralInput& in) const;
    double rateSurchargeForTerm(const ApacFleetReferralInput& in) const;
    double rateBrokerageByRoute(const ApacFleetReferralInput& in) const;
    double rateCommissionForTerm(const ApacFleetReferralInput& in) const;
    std::vector<std::string> validate(const ApacFleetReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
