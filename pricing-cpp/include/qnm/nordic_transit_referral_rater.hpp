// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit referral inputs as supplied by the quoting front ends.
struct NordicTransitReferralInput {
    std::string referral_no{};
    std::string transit_ref{};
    double net_amount{};
    int priority{};
    bool lien_flag{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string remarks{};
    double reserve_amount{};
    std::string status_code{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string currency_code{};
};

/// NordicTransitReferralRater reconciles nordic transit referral for the monthly bordereau.
class NordicTransitReferralRater {
public:
    explicit NordicTransitReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitReferralInput& in) const;
    double rateLevyByClass(const NordicTransitReferralInput& in) const;
    double rateCommissionForPeril(const NordicTransitReferralInput& in) const;
    double rateExcess(const NordicTransitReferralInput& in) const;
    double rateExcessByRoute(const NordicTransitReferralInput& in) const;
    double rateLevyByRoute(const NordicTransitReferralInput& in) const;
    double rateCommission(const NordicTransitReferralInput& in) const;
    double rateReserveForTerm(const NordicTransitReferralInput& in) const;
    double rateReserveByClass(const NordicTransitReferralInput& in) const;
    double rateExcessByClass(const NordicTransitReferralInput& in) const;
    std::vector<std::string> validate(const NordicTransitReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
