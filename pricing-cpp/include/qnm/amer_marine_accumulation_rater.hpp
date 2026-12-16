// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine accumulation inputs as supplied by the quoting front ends.
struct AmerMarineAccumulationInput {
    std::string accumulation_no{};
    std::string marine_ref{};
    std::string created_by{};
    std::string contact_email{};
    std::string effective_date{};
    double gross_amount{};
    std::string country_code{};
    std::string vessel_name{};
    std::string surveyor_ref{};
};

/// AmerMarineAccumulationRater re-rates amer marine accumulation before it reaches the ledger.
class AmerMarineAccumulationRater {
public:
    explicit AmerMarineAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineAccumulationInput& in) const;
    double rateBrokerageForPeril(const AmerMarineAccumulationInput& in) const;
    double rateLevyByRoute(const AmerMarineAccumulationInput& in) const;
    double rateSurchargeByAge(const AmerMarineAccumulationInput& in) const;
    double rateCommissionByAge(const AmerMarineAccumulationInput& in) const;
    std::vector<std::string> validate(const AmerMarineAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
