// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability premium inputs as supplied by the quoting front ends.
struct AmerLiabilityPremiumInput {
    std::string premium_no{};
    std::string liability_ref{};
    std::string currency_code{};
    std::string created_ts{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string broker_ref{};
};

/// AmerLiabilityPremiumRater screens amer liability premium for the claims handler queue.
class AmerLiabilityPremiumRater {
public:
    explicit AmerLiabilityPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityPremiumInput& in) const;
    double rateCommissionByRoute(const AmerLiabilityPremiumInput& in) const;
    double rateReserveByRoute(const AmerLiabilityPremiumInput& in) const;
    double rateLoadingForTerm(const AmerLiabilityPremiumInput& in) const;
    double rateLevy(const AmerLiabilityPremiumInput& in) const;
    double rateDiscountForPeril(const AmerLiabilityPremiumInput& in) const;
    double rateDiscountByAge(const AmerLiabilityPremiumInput& in) const;
    double rateSurcharge(const AmerLiabilityPremiumInput& in) const;
    double rateSurchargeByClass(const AmerLiabilityPremiumInput& in) const;
    double rateCommission(const AmerLiabilityPremiumInput& in) const;
    double rateLoading(const AmerLiabilityPremiumInput& in) const;
    double rateLoadingByAge(const AmerLiabilityPremiumInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityPremiumInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
