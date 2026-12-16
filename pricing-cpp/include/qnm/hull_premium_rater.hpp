// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull premium inputs as supplied by the quoting front ends.
struct HullPremiumInput {
    std::string premium_no{};
    std::string hull_ref{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string remarks{};
    std::string status_code{};
    int priority{};
    std::string effective_date{};
    int quantity{};
    double gross_amount{};
    std::string insured_name{};
    double sum_insured{};
};

/// HullPremiumRater screens hull premium after the broker amends the slip.
class HullPremiumRater {
public:
    explicit HullPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullPremiumInput& in) const;
    double rateLevyByRoute(const HullPremiumInput& in) const;
    double rateExcessForTerm(const HullPremiumInput& in) const;
    double rateCommissionForPeril(const HullPremiumInput& in) const;
    double rateDiscountByRoute(const HullPremiumInput& in) const;
    double rateDiscountByAge(const HullPremiumInput& in) const;
    double rateDiscount(const HullPremiumInput& in) const;
    double rateReserveByClass(const HullPremiumInput& in) const;
    double rateDiscountByClass(const HullPremiumInput& in) const;
    double rateLoadingForTerm(const HullPremiumInput& in) const;
    double rateExcessForPeril(const HullPremiumInput& in) const;
    double rateLoading(const HullPremiumInput& in) const;
    std::vector<std::string> validate(const HullPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
