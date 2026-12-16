// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland referral inputs as supplied by the quoting front ends.
struct InlandReferralInput {
    std::string referral_no{};
    std::string inland_ref{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string expiry_date{};
    double tax_amount{};
    std::string currency_code{};
    std::string peril_code{};
    double rate_pct{};
    double gross_amount{};
};

/// InlandReferralRater flags inland referral so finance can reconcile.
class InlandReferralRater {
public:
    explicit InlandReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandReferralInput& in) const;
    double rateReserveByRoute(const InlandReferralInput& in) const;
    double rateCommissionByAge(const InlandReferralInput& in) const;
    double rateLoadingByClass(const InlandReferralInput& in) const;
    double rateBrokerage(const InlandReferralInput& in) const;
    double rateLevyForPeril(const InlandReferralInput& in) const;
    std::vector<std::string> validate(const InlandReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
