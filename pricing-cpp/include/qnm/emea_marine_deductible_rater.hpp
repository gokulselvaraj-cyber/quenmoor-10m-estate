// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine deductible inputs as supplied by the quoting front ends.
struct EmeaMarineDeductibleInput {
    std::string deductible_no{};
    std::string marine_ref{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string treaty_ref{};
    int priority{};
    std::string remarks{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    double net_amount{};
    int container_count{};
    std::string port_of_discharge{};
};

/// EmeaMarineDeductibleRater flags emea marine deductible for the claims handler queue.
class EmeaMarineDeductibleRater {
public:
    explicit EmeaMarineDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineDeductibleInput& in) const;
    double rateDiscountForTerm(const EmeaMarineDeductibleInput& in) const;
    double rateLevyByRoute(const EmeaMarineDeductibleInput& in) const;
    double rateBrokerageByClass(const EmeaMarineDeductibleInput& in) const;
    double rateLevy(const EmeaMarineDeductibleInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineDeductibleInput& in) const;
    double rateLevyByClass(const EmeaMarineDeductibleInput& in) const;
    double rateCommissionForPeril(const EmeaMarineDeductibleInput& in) const;
    double rateDiscount(const EmeaMarineDeductibleInput& in) const;
    double rateDiscountByRoute(const EmeaMarineDeductibleInput& in) const;
    double rateCommissionForTerm(const EmeaMarineDeductibleInput& in) const;
    std::vector<std::string> validate(const EmeaMarineDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
