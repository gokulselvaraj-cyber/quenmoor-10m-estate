// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo accumulation inputs as supplied by the quoting front ends.
struct NordicCargoAccumulationInput {
    std::string accumulation_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    bool lien_flag{};
    double sum_insured{};
    std::string country_code{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string contact_email{};
};

/// NordicCargoAccumulationRater flags nordic cargo accumulation after the broker amends the slip.
class NordicCargoAccumulationRater {
public:
    explicit NordicCargoAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoAccumulationInput& in) const;
    double rateCommissionByAge(const NordicCargoAccumulationInput& in) const;
    double rateExcessForPeril(const NordicCargoAccumulationInput& in) const;
    double rateReserve(const NordicCargoAccumulationInput& in) const;
    double rateBrokerageByRoute(const NordicCargoAccumulationInput& in) const;
    double rateSurcharge(const NordicCargoAccumulationInput& in) const;
    double rateCommissionForTerm(const NordicCargoAccumulationInput& in) const;
    double rateSurchargeByAge(const NordicCargoAccumulationInput& in) const;
    std::vector<std::string> validate(const NordicCargoAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
