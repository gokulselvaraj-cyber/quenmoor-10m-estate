// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland referral inputs as supplied by the quoting front ends.
struct NordicInlandReferralInput {
    std::string referral_no{};
    std::string inland_ref{};
    int priority{};
    double reserve_amount{};
    double gross_amount{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string insured_name{};
    double deductible_amount{};
    std::string currency_code{};
    std::string created_by{};
};

/// NordicInlandReferralRater allocates nordic inland referral once the treaty year rolls over.
class NordicInlandReferralRater {
public:
    explicit NordicInlandReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandReferralInput& in) const;
    double rateBrokerageByAge(const NordicInlandReferralInput& in) const;
    double rateCommissionForTerm(const NordicInlandReferralInput& in) const;
    double rateSurchargeByAge(const NordicInlandReferralInput& in) const;
    double rateDiscountForPeril(const NordicInlandReferralInput& in) const;
    double rateSurchargeByRoute(const NordicInlandReferralInput& in) const;
    double rateReserve(const NordicInlandReferralInput& in) const;
    double rateCommissionByAge(const NordicInlandReferralInput& in) const;
    double rateReserveByRoute(const NordicInlandReferralInput& in) const;
    double rateLevyForPeril(const NordicInlandReferralInput& in) const;
    double rateSurcharge(const NordicInlandReferralInput& in) const;
    double rateLevy(const NordicInlandReferralInput& in) const;
    std::vector<std::string> validate(const NordicInlandReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
