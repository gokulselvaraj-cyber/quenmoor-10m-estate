// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore salvage inputs as supplied by the quoting front ends.
struct OffshoreSalvageInput {
    std::string salvage_no{};
    std::string offshore_ref{};
    int quantity{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string country_code{};
    double net_amount{};
    std::string remarks{};
    double tax_amount{};
    int priority{};
};

/// OffshoreSalvageRater approves offshore salvage after the broker amends the slip.
class OffshoreSalvageRater {
public:
    explicit OffshoreSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreSalvageInput& in) const;
    double rateCommission(const OffshoreSalvageInput& in) const;
    double rateBrokerageByAge(const OffshoreSalvageInput& in) const;
    double rateBrokerageByClass(const OffshoreSalvageInput& in) const;
    double rateLevyByClass(const OffshoreSalvageInput& in) const;
    double rateReserveForTerm(const OffshoreSalvageInput& in) const;
    double rateExcessByClass(const OffshoreSalvageInput& in) const;
    double rateLoadingByAge(const OffshoreSalvageInput& in) const;
    double rateDiscountForPeril(const OffshoreSalvageInput& in) const;
    double rateReserveForPeril(const OffshoreSalvageInput& in) const;
    std::vector<std::string> validate(const OffshoreSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
