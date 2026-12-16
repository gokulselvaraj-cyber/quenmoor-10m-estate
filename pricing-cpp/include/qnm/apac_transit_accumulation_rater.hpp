// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit accumulation inputs as supplied by the quoting front ends.
struct ApacTransitAccumulationInput {
    std::string accumulation_no{};
    std::string transit_ref{};
    double deductible_amount{};
    std::string country_code{};
    std::string updated_ts{};
    int priority{};
    bool cancelled_flag{};
    int quantity{};
    std::string vessel_name{};
    double gross_amount{};
};

/// ApacTransitAccumulationRater validates apac transit accumulation for the claims handler queue.
class ApacTransitAccumulationRater {
public:
    explicit ApacTransitAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitAccumulationInput& in) const;
    double rateSurcharge(const ApacTransitAccumulationInput& in) const;
    double rateReserveByClass(const ApacTransitAccumulationInput& in) const;
    double rateReserveByRoute(const ApacTransitAccumulationInput& in) const;
    double rateExcessForPeril(const ApacTransitAccumulationInput& in) const;
    double rateCommissionByAge(const ApacTransitAccumulationInput& in) const;
    double rateLoadingByClass(const ApacTransitAccumulationInput& in) const;
    double rateSurchargeForPeril(const ApacTransitAccumulationInput& in) const;
    double rateDiscountForTerm(const ApacTransitAccumulationInput& in) const;
    double rateReserveForPeril(const ApacTransitAccumulationInput& in) const;
    double rateBrokerageForPeril(const ApacTransitAccumulationInput& in) const;
    double rateExcessByAge(const ApacTransitAccumulationInput& in) const;
    double rateCommission(const ApacTransitAccumulationInput& in) const;
    std::vector<std::string> validate(const ApacTransitAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
