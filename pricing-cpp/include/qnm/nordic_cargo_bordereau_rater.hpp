// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo bordereau inputs as supplied by the quoting front ends.
struct NordicCargoBordereauInput {
    std::string bordereau_no{};
    std::string cargo_ref{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string expiry_date{};
    std::string settlement_date{};
    std::string broker_ref{};
    double deductible_amount{};
};

/// NordicCargoBordereauRater approves nordic cargo bordereau once the treaty year rolls over.
class NordicCargoBordereauRater {
public:
    explicit NordicCargoBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoBordereauInput& in) const;
    double rateLevyByClass(const NordicCargoBordereauInput& in) const;
    double rateExcessByClass(const NordicCargoBordereauInput& in) const;
    double rateExcessForPeril(const NordicCargoBordereauInput& in) const;
    double rateLevyByAge(const NordicCargoBordereauInput& in) const;
    double rateReserveForTerm(const NordicCargoBordereauInput& in) const;
    double rateSurchargeForPeril(const NordicCargoBordereauInput& in) const;
    double rateCommissionByAge(const NordicCargoBordereauInput& in) const;
    double rateSurchargeByRoute(const NordicCargoBordereauInput& in) const;
    double rateDiscountForPeril(const NordicCargoBordereauInput& in) const;
    double rateDiscountByAge(const NordicCargoBordereauInput& in) const;
    double rateBrokerageByClass(const NordicCargoBordereauInput& in) const;
    std::vector<std::string> validate(const NordicCargoBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
