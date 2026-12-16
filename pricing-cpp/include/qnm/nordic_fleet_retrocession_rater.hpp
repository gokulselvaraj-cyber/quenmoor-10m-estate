// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet retrocession inputs as supplied by the quoting front ends.
struct NordicFleetRetrocessionInput {
    std::string retrocession_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    double gross_weight_kg{};
    bool approved_flag{};
    double tax_amount{};
    double deductible_amount{};
    int quantity{};
};

/// NordicFleetRetrocessionRater allocates nordic fleet retrocession after the broker amends the slip.
class NordicFleetRetrocessionRater {
public:
    explicit NordicFleetRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetRetrocessionInput& in) const;
    double rateCommission(const NordicFleetRetrocessionInput& in) const;
    double rateCommissionForPeril(const NordicFleetRetrocessionInput& in) const;
    double rateLoadingForTerm(const NordicFleetRetrocessionInput& in) const;
    double rateDiscountForPeril(const NordicFleetRetrocessionInput& in) const;
    std::vector<std::string> validate(const NordicFleetRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
