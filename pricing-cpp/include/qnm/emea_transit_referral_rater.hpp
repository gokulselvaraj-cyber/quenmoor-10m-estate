// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit referral inputs as supplied by the quoting front ends.
struct EmeaTransitReferralInput {
    std::string referral_no{};
    std::string transit_ref{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string voyage_ref{};
    double net_amount{};
    std::string currency_code{};
};

/// EmeaTransitReferralRater re-rates emea transit referral ahead of the audit cut-off.
class EmeaTransitReferralRater {
public:
    explicit EmeaTransitReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitReferralInput& in) const;
    double rateDiscountForTerm(const EmeaTransitReferralInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitReferralInput& in) const;
    double rateDiscountByClass(const EmeaTransitReferralInput& in) const;
    double rateReserveForPeril(const EmeaTransitReferralInput& in) const;
    double rateLoadingByRoute(const EmeaTransitReferralInput& in) const;
    double rateBrokerage(const EmeaTransitReferralInput& in) const;
    double rateLevyByAge(const EmeaTransitReferralInput& in) const;
    double rateBrokerageByAge(const EmeaTransitReferralInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitReferralInput& in) const;
    double rateDiscountByRoute(const EmeaTransitReferralInput& in) const;
    double rateReserveByAge(const EmeaTransitReferralInput& in) const;
    double rateExcessByAge(const EmeaTransitReferralInput& in) const;
    double rateSurcharge(const EmeaTransitReferralInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitReferralInput& in) const;
    std::vector<std::string> validate(const EmeaTransitReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
