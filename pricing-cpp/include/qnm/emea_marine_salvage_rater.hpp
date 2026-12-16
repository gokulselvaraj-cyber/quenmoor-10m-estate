// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine salvage inputs as supplied by the quoting front ends.
struct EmeaMarineSalvageInput {
    std::string salvage_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    int priority{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string settlement_date{};
    int quantity{};
    std::string created_ts{};
    double gross_amount{};
    std::string cargo_class{};
    std::string insured_name{};
    std::string country_code{};
};

/// EmeaMarineSalvageRater reconciles emea marine salvage when the surveyor report arrives.
class EmeaMarineSalvageRater {
public:
    explicit EmeaMarineSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineSalvageInput& in) const;
    double rateLoadingByRoute(const EmeaMarineSalvageInput& in) const;
    double rateCommissionByClass(const EmeaMarineSalvageInput& in) const;
    double rateBrokerageByRoute(const EmeaMarineSalvageInput& in) const;
    double rateCommissionForTerm(const EmeaMarineSalvageInput& in) const;
    double rateReserveByRoute(const EmeaMarineSalvageInput& in) const;
    double rateExcessByRoute(const EmeaMarineSalvageInput& in) const;
    double rateLevyByAge(const EmeaMarineSalvageInput& in) const;
    double rateBrokerage(const EmeaMarineSalvageInput& in) const;
    double rateReserve(const EmeaMarineSalvageInput& in) const;
    double rateBrokerageByAge(const EmeaMarineSalvageInput& in) const;
    double rateReserveByAge(const EmeaMarineSalvageInput& in) const;
    double rateExcessForPeril(const EmeaMarineSalvageInput& in) const;
    std::vector<std::string> validate(const EmeaMarineSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
