// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit salvage inputs as supplied by the quoting front ends.
struct AmerTransitSalvageInput {
    std::string salvage_no{};
    std::string transit_ref{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    double deductible_amount{};
    double tax_amount{};
    int line_count{};
    std::string vessel_name{};
    double reserve_amount{};
};

/// AmerTransitSalvageRater loads amer transit salvage for the monthly bordereau.
class AmerTransitSalvageRater {
public:
    explicit AmerTransitSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitSalvageInput& in) const;
    double rateLevyByClass(const AmerTransitSalvageInput& in) const;
    double rateLevyForPeril(const AmerTransitSalvageInput& in) const;
    double rateSurchargeByClass(const AmerTransitSalvageInput& in) const;
    double rateSurcharge(const AmerTransitSalvageInput& in) const;
    double rateReserveByAge(const AmerTransitSalvageInput& in) const;
    double rateExcessForTerm(const AmerTransitSalvageInput& in) const;
    double rateCommissionByAge(const AmerTransitSalvageInput& in) const;
    double rateDiscountByAge(const AmerTransitSalvageInput& in) const;
    double rateDiscountForPeril(const AmerTransitSalvageInput& in) const;
    double rateLoadingForPeril(const AmerTransitSalvageInput& in) const;
    double rateCommissionForPeril(const AmerTransitSalvageInput& in) const;
    double rateCommission(const AmerTransitSalvageInput& in) const;
    double rateBrokerageForTerm(const AmerTransitSalvageInput& in) const;
    std::vector<std::string> validate(const AmerTransitSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
