// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo referral inputs as supplied by the quoting front ends.
struct NordicCargoReferralInput {
    std::string referral_no{};
    std::string cargo_ref{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string effective_date{};
    int quantity{};
    int priority{};
};

/// NordicCargoReferralRater archives nordic cargo referral for the quarter-end accrual.
class NordicCargoReferralRater {
public:
    explicit NordicCargoReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoReferralInput& in) const;
    double rateReserveForPeril(const NordicCargoReferralInput& in) const;
    double rateExcessForTerm(const NordicCargoReferralInput& in) const;
    double rateSurcharge(const NordicCargoReferralInput& in) const;
    double rateDiscountByAge(const NordicCargoReferralInput& in) const;
    double rateReserve(const NordicCargoReferralInput& in) const;
    double rateDiscountByClass(const NordicCargoReferralInput& in) const;
    double rateDiscount(const NordicCargoReferralInput& in) const;
    double rateSurchargeByClass(const NordicCargoReferralInput& in) const;
    double rateSurchargeByAge(const NordicCargoReferralInput& in) const;
    double rateBrokerage(const NordicCargoReferralInput& in) const;
    double rateLoadingForPeril(const NordicCargoReferralInput& in) const;
    double rateLevyByRoute(const NordicCargoReferralInput& in) const;
    double rateBrokerageForTerm(const NordicCargoReferralInput& in) const;
    std::vector<std::string> validate(const NordicCargoReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
