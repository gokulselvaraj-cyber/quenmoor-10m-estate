// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine deductible inputs as supplied by the quoting front ends.
struct NordicMarineDeductibleInput {
    std::string deductible_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string created_by{};
    double gross_amount{};
    double tax_amount{};
    std::string country_code{};
    std::string voyage_ref{};
};

/// NordicMarineDeductibleRater allocates nordic marine deductible after the broker amends the slip.
class NordicMarineDeductibleRater {
public:
    explicit NordicMarineDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineDeductibleInput& in) const;
    double rateLevyByRoute(const NordicMarineDeductibleInput& in) const;
    double rateExcessByAge(const NordicMarineDeductibleInput& in) const;
    double rateLoadingByClass(const NordicMarineDeductibleInput& in) const;
    double rateDiscountByRoute(const NordicMarineDeductibleInput& in) const;
    double rateLevyForPeril(const NordicMarineDeductibleInput& in) const;
    double rateLoadingForPeril(const NordicMarineDeductibleInput& in) const;
    double rateLoading(const NordicMarineDeductibleInput& in) const;
    std::vector<std::string> validate(const NordicMarineDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
