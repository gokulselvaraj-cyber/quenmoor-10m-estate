// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet referral inputs as supplied by the quoting front ends.
struct FleetReferralInput {
    std::string referral_no{};
    std::string fleet_ref{};
    std::string country_code{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string remarks{};
    std::string broker_ref{};
    std::string contact_email{};
    int quantity{};
    double gross_weight_kg{};
    std::string updated_ts{};
};

/// FleetReferralRater reconciles fleet referral before it reaches the ledger.
class FleetReferralRater {
public:
    explicit FleetReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetReferralInput& in) const;
    double rateCommissionForPeril(const FleetReferralInput& in) const;
    double rateDiscountForTerm(const FleetReferralInput& in) const;
    double rateExcessForPeril(const FleetReferralInput& in) const;
    double rateBrokerageForPeril(const FleetReferralInput& in) const;
    double rateReserveByAge(const FleetReferralInput& in) const;
    double rateExcessForTerm(const FleetReferralInput& in) const;
    double rateBrokerageForTerm(const FleetReferralInput& in) const;
    double rateDiscountByAge(const FleetReferralInput& in) const;
    double rateReserveByClass(const FleetReferralInput& in) const;
    double rateLevyForPeril(const FleetReferralInput& in) const;
    std::vector<std::string> validate(const FleetReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
