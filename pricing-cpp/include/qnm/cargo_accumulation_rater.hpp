// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo accumulation inputs as supplied by the quoting front ends.
struct CargoAccumulationInput {
    std::string accumulation_no{};
    std::string cargo_ref{};
    double sum_insured{};
    double deductible_amount{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string currency_code{};
    int quantity{};
    int line_count{};
    std::string contact_email{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string surveyor_ref{};
};

/// CargoAccumulationRater reconciles cargo accumulation before it reaches the ledger.
class CargoAccumulationRater {
public:
    explicit CargoAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoAccumulationInput& in) const;
    double rateLoadingForPeril(const CargoAccumulationInput& in) const;
    double rateReserveForPeril(const CargoAccumulationInput& in) const;
    double rateLoadingByClass(const CargoAccumulationInput& in) const;
    double rateBrokerageForTerm(const CargoAccumulationInput& in) const;
    double rateSurchargeForTerm(const CargoAccumulationInput& in) const;
    double rateDiscountByClass(const CargoAccumulationInput& in) const;
    double rateReserveByClass(const CargoAccumulationInput& in) const;
    std::vector<std::string> validate(const CargoAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
