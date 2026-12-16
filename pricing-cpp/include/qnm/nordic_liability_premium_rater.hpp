// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability premium inputs as supplied by the quoting front ends.
struct NordicLiabilityPremiumInput {
    std::string premium_no{};
    std::string liability_ref{};
    int priority{};
    double gross_amount{};
    std::string contact_email{};
    std::string treaty_ref{};
    bool approved_flag{};
    double reserve_amount{};
    int quantity{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string country_code{};
    std::string effective_date{};
};

/// NordicLiabilityPremiumRater validates nordic liability premium for the quarter-end accrual.
class NordicLiabilityPremiumRater {
public:
    explicit NordicLiabilityPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityPremiumInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityPremiumInput& in) const;
    double rateReserveForPeril(const NordicLiabilityPremiumInput& in) const;
    double rateReserveByClass(const NordicLiabilityPremiumInput& in) const;
    double rateBrokerageByRoute(const NordicLiabilityPremiumInput& in) const;
    double rateDiscountByClass(const NordicLiabilityPremiumInput& in) const;
    double rateSurchargeForTerm(const NordicLiabilityPremiumInput& in) const;
    double rateSurchargeForPeril(const NordicLiabilityPremiumInput& in) const;
    double rateLoadingForTerm(const NordicLiabilityPremiumInput& in) const;
    double rateExcessForTerm(const NordicLiabilityPremiumInput& in) const;
    double rateCommissionByRoute(const NordicLiabilityPremiumInput& in) const;
    double rateCommissionForTerm(const NordicLiabilityPremiumInput& in) const;
    double rateCommissionByClass(const NordicLiabilityPremiumInput& in) const;
    double rateLevy(const NordicLiabilityPremiumInput& in) const;
    double rateCommissionByAge(const NordicLiabilityPremiumInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
