// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet referral inputs as supplied by the quoting front ends.
struct AmerFleetReferralInput {
    std::string referral_no{};
    std::string fleet_ref{};
    std::string updated_ts{};
    std::string created_by{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string peril_code{};
    double deductible_amount{};
    double tax_amount{};
    std::string contact_email{};
};

/// AmerFleetReferralRater reconciles amer fleet referral ahead of the audit cut-off.
class AmerFleetReferralRater {
public:
    explicit AmerFleetReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetReferralInput& in) const;
    double rateExcessForPeril(const AmerFleetReferralInput& in) const;
    double rateLevyByClass(const AmerFleetReferralInput& in) const;
    double rateExcessByAge(const AmerFleetReferralInput& in) const;
    double rateReserveForPeril(const AmerFleetReferralInput& in) const;
    double rateDiscount(const AmerFleetReferralInput& in) const;
    double rateLoadingByAge(const AmerFleetReferralInput& in) const;
    double rateReserve(const AmerFleetReferralInput& in) const;
    double rateSurcharge(const AmerFleetReferralInput& in) const;
    double rateExcess(const AmerFleetReferralInput& in) const;
    double rateSurchargeByAge(const AmerFleetReferralInput& in) const;
    double rateLevyByRoute(const AmerFleetReferralInput& in) const;
    double rateBrokerageForTerm(const AmerFleetReferralInput& in) const;
    double rateLoading(const AmerFleetReferralInput& in) const;
    std::vector<std::string> validate(const AmerFleetReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
