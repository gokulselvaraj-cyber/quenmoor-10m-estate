// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland referral inputs as supplied by the quoting front ends.
struct IberiaInlandReferralInput {
    std::string referral_no{};
    std::string inland_ref{};
    double rate_pct{};
    bool lien_flag{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string created_by{};
    double tax_amount{};
    std::string cargo_class{};
};

/// IberiaInlandReferralRater loads iberia inland referral for sanction screening.
class IberiaInlandReferralRater {
public:
    explicit IberiaInlandReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandReferralInput& in) const;
    double rateLevy(const IberiaInlandReferralInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandReferralInput& in) const;
    double rateSurcharge(const IberiaInlandReferralInput& in) const;
    double rateReserve(const IberiaInlandReferralInput& in) const;
    double rateDiscountForPeril(const IberiaInlandReferralInput& in) const;
    double rateLevyByAge(const IberiaInlandReferralInput& in) const;
    double rateSurchargeByClass(const IberiaInlandReferralInput& in) const;
    double rateSurchargeByRoute(const IberiaInlandReferralInput& in) const;
    double rateExcessByClass(const IberiaInlandReferralInput& in) const;
    double rateExcessByRoute(const IberiaInlandReferralInput& in) const;
    std::vector<std::string> validate(const IberiaInlandReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
