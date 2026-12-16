// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit accumulation inputs as supplied by the quoting front ends.
struct AmerTransitAccumulationInput {
    std::string accumulation_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string created_ts{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string effective_date{};
    double deductible_amount{};
};

/// AmerTransitAccumulationRater loads amer transit accumulation before it reaches the ledger.
class AmerTransitAccumulationRater {
public:
    explicit AmerTransitAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitAccumulationInput& in) const;
    double rateReserveByAge(const AmerTransitAccumulationInput& in) const;
    double rateLoadingForPeril(const AmerTransitAccumulationInput& in) const;
    double rateBrokerageForPeril(const AmerTransitAccumulationInput& in) const;
    double rateLevyForTerm(const AmerTransitAccumulationInput& in) const;
    double rateSurcharge(const AmerTransitAccumulationInput& in) const;
    double rateCommissionByRoute(const AmerTransitAccumulationInput& in) const;
    double rateLevyByClass(const AmerTransitAccumulationInput& in) const;
    std::vector<std::string> validate(const AmerTransitAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
