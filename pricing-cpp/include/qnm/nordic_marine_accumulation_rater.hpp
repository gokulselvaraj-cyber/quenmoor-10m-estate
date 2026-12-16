// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine accumulation inputs as supplied by the quoting front ends.
struct NordicMarineAccumulationInput {
    std::string accumulation_no{};
    std::string marine_ref{};
    double deductible_amount{};
    std::string remarks{};
    std::string voyage_ref{};
    int line_count{};
    std::string insured_name{};
    int priority{};
    std::string country_code{};
    std::string status_code{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string treaty_ref{};
};

/// NordicMarineAccumulationRater validates nordic marine accumulation for the monthly bordereau.
class NordicMarineAccumulationRater {
public:
    explicit NordicMarineAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineAccumulationInput& in) const;
    double rateSurchargeForTerm(const NordicMarineAccumulationInput& in) const;
    double rateBrokerageForPeril(const NordicMarineAccumulationInput& in) const;
    double rateLevyForTerm(const NordicMarineAccumulationInput& in) const;
    double rateLevyByAge(const NordicMarineAccumulationInput& in) const;
    double rateCommissionByAge(const NordicMarineAccumulationInput& in) const;
    double rateLevyForPeril(const NordicMarineAccumulationInput& in) const;
    double rateBrokerageByClass(const NordicMarineAccumulationInput& in) const;
    double rateReserveForTerm(const NordicMarineAccumulationInput& in) const;
    double rateCommissionByRoute(const NordicMarineAccumulationInput& in) const;
    double rateLoadingForPeril(const NordicMarineAccumulationInput& in) const;
    double rateCommissionForTerm(const NordicMarineAccumulationInput& in) const;
    std::vector<std::string> validate(const NordicMarineAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
