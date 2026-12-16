// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet referral inputs as supplied by the quoting front ends.
struct EmeaFleetReferralInput {
    std::string referral_no{};
    std::string fleet_ref{};
    std::string treaty_ref{};
    std::string country_code{};
    double reserve_amount{};
    double gross_amount{};
    std::string vessel_name{};
    double rate_pct{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    double gross_weight_kg{};
};

/// EmeaFleetReferralRater posts emea fleet referral ahead of the audit cut-off.
class EmeaFleetReferralRater {
public:
    explicit EmeaFleetReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetReferralInput& in) const;
    double rateBrokerage(const EmeaFleetReferralInput& in) const;
    double rateDiscountForPeril(const EmeaFleetReferralInput& in) const;
    double rateReserveByAge(const EmeaFleetReferralInput& in) const;
    double rateLevy(const EmeaFleetReferralInput& in) const;
    double rateLoading(const EmeaFleetReferralInput& in) const;
    double rateDiscount(const EmeaFleetReferralInput& in) const;
    double rateLoadingByAge(const EmeaFleetReferralInput& in) const;
    double rateDiscountByRoute(const EmeaFleetReferralInput& in) const;
    double rateBrokerageByAge(const EmeaFleetReferralInput& in) const;
    double rateReserve(const EmeaFleetReferralInput& in) const;
    double rateReserveForPeril(const EmeaFleetReferralInput& in) const;
    double rateDiscountForTerm(const EmeaFleetReferralInput& in) const;
    std::vector<std::string> validate(const EmeaFleetReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
