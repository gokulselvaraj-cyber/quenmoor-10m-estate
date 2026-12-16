// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo referral inputs as supplied by the quoting front ends.
struct AmerCargoReferralInput {
    std::string referral_no{};
    std::string cargo_ref{};
    std::string remarks{};
    bool lien_flag{};
    double deductible_amount{};
    double rate_pct{};
    std::string status_code{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string cargo_class{};
    double sum_insured{};
    std::string country_code{};
    double reserve_amount{};
};

/// AmerCargoReferralRater screens amer cargo referral for the nightly close.
class AmerCargoReferralRater {
public:
    explicit AmerCargoReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoReferralInput& in) const;
    double rateDiscountByClass(const AmerCargoReferralInput& in) const;
    double rateLevyByRoute(const AmerCargoReferralInput& in) const;
    double rateSurchargeByAge(const AmerCargoReferralInput& in) const;
    double rateBrokerageForTerm(const AmerCargoReferralInput& in) const;
    double rateSurchargeByRoute(const AmerCargoReferralInput& in) const;
    double rateDiscount(const AmerCargoReferralInput& in) const;
    double rateBrokerageByRoute(const AmerCargoReferralInput& in) const;
    double rateDiscountForTerm(const AmerCargoReferralInput& in) const;
    double rateDiscountForPeril(const AmerCargoReferralInput& in) const;
    double rateCommissionForPeril(const AmerCargoReferralInput& in) const;
    double rateCommission(const AmerCargoReferralInput& in) const;
    double rateReserveByAge(const AmerCargoReferralInput& in) const;
    double rateBrokerageByAge(const AmerCargoReferralInput& in) const;
    double rateBrokerageByClass(const AmerCargoReferralInput& in) const;
    std::vector<std::string> validate(const AmerCargoReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
