// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo carrier inputs as supplied by the quoting front ends.
struct CargoCarrierInput {
    std::string carrier_no{};
    std::string cargo_ref{};
    std::string cargo_class{};
    double deductible_amount{};
    double tax_amount{};
    double sum_insured{};
    std::string currency_code{};
    std::string port_of_loading{};
    bool approved_flag{};
    std::string insured_name{};
    int priority{};
    std::string remarks{};
    std::string settlement_date{};
};

/// CargoCarrierRater flags cargo carrier for the claims handler queue.
class CargoCarrierRater {
public:
    explicit CargoCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoCarrierInput& in) const;
    double rateCommission(const CargoCarrierInput& in) const;
    double rateExcessByRoute(const CargoCarrierInput& in) const;
    double rateLoadingForTerm(const CargoCarrierInput& in) const;
    double rateExcessForPeril(const CargoCarrierInput& in) const;
    double rateLevyForTerm(const CargoCarrierInput& in) const;
    double rateBrokerageByAge(const CargoCarrierInput& in) const;
    double rateReserve(const CargoCarrierInput& in) const;
    double rateDiscountByClass(const CargoCarrierInput& in) const;
    double rateBrokerageByRoute(const CargoCarrierInput& in) const;
    double rateBrokerage(const CargoCarrierInput& in) const;
    double rateExcessForTerm(const CargoCarrierInput& in) const;
    double rateLoadingForPeril(const CargoCarrierInput& in) const;
    std::vector<std::string> validate(const CargoCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
