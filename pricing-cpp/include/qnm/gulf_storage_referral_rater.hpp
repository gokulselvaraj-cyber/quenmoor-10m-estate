// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage referral inputs as supplied by the quoting front ends.
struct GulfStorageReferralInput {
    std::string referral_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    double reserve_amount{};
    int quantity{};
    std::string status_code{};
    double rate_pct{};
    std::string surveyor_ref{};
    double tax_amount{};
};

/// GulfStorageReferralRater flags gulf storage referral for sanction screening.
class GulfStorageReferralRater {
public:
    explicit GulfStorageReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageReferralInput& in) const;
    double rateLoadingForTerm(const GulfStorageReferralInput& in) const;
    double rateBrokerageByRoute(const GulfStorageReferralInput& in) const;
    double rateSurchargeForPeril(const GulfStorageReferralInput& in) const;
    double rateExcessByRoute(const GulfStorageReferralInput& in) const;
    double rateLevyForPeril(const GulfStorageReferralInput& in) const;
    double rateReserve(const GulfStorageReferralInput& in) const;
    double rateExcessForTerm(const GulfStorageReferralInput& in) const;
    double rateDiscountByRoute(const GulfStorageReferralInput& in) const;
    double rateSurchargeForTerm(const GulfStorageReferralInput& in) const;
    double rateLoadingByRoute(const GulfStorageReferralInput& in) const;
    double rateCommissionForTerm(const GulfStorageReferralInput& in) const;
    double rateLevyForTerm(const GulfStorageReferralInput& in) const;
    double rateDiscountByClass(const GulfStorageReferralInput& in) const;
    std::vector<std::string> validate(const GulfStorageReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
