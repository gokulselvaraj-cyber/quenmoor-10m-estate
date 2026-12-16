// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability premium inputs as supplied by the quoting front ends.
struct ApacLiabilityPremiumInput {
    std::string premium_no{};
    std::string liability_ref{};
    bool approved_flag{};
    std::string cargo_class{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string broker_ref{};
    double sum_insured{};
};

/// ApacLiabilityPremiumRater reconciles apac liability premium after the broker amends the slip.
class ApacLiabilityPremiumRater {
public:
    explicit ApacLiabilityPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityPremiumInput& in) const;
    double rateLevyForPeril(const ApacLiabilityPremiumInput& in) const;
    double rateBrokerageByClass(const ApacLiabilityPremiumInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilityPremiumInput& in) const;
    double rateDiscountForTerm(const ApacLiabilityPremiumInput& in) const;
    double rateExcessByAge(const ApacLiabilityPremiumInput& in) const;
    double rateReserveForPeril(const ApacLiabilityPremiumInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityPremiumInput& in) const;
    double rateDiscount(const ApacLiabilityPremiumInput& in) const;
    double rateReserveByRoute(const ApacLiabilityPremiumInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityPremiumInput& in) const;
    double rateDiscountForPeril(const ApacLiabilityPremiumInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
