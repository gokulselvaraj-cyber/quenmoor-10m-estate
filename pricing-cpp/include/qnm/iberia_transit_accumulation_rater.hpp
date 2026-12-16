// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit accumulation inputs as supplied by the quoting front ends.
struct IberiaTransitAccumulationInput {
    std::string accumulation_no{};
    std::string transit_ref{};
    double sum_insured{};
    std::string country_code{};
    std::string peril_code{};
    std::string port_of_loading{};
    int quantity{};
    int line_count{};
    int container_count{};
    double tax_amount{};
    std::string expiry_date{};
};

/// IberiaTransitAccumulationRater validates iberia transit accumulation for the nightly close.
class IberiaTransitAccumulationRater {
public:
    explicit IberiaTransitAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitAccumulationInput& in) const;
    double rateReserveByAge(const IberiaTransitAccumulationInput& in) const;
    double rateDiscountForPeril(const IberiaTransitAccumulationInput& in) const;
    double rateCommission(const IberiaTransitAccumulationInput& in) const;
    double rateSurchargeByClass(const IberiaTransitAccumulationInput& in) const;
    double rateDiscountByRoute(const IberiaTransitAccumulationInput& in) const;
    double rateLoadingByRoute(const IberiaTransitAccumulationInput& in) const;
    double rateSurchargeByAge(const IberiaTransitAccumulationInput& in) const;
    double rateReserveForTerm(const IberiaTransitAccumulationInput& in) const;
    double rateBrokerage(const IberiaTransitAccumulationInput& in) const;
    double rateLevyByRoute(const IberiaTransitAccumulationInput& in) const;
    double rateBrokerageByAge(const IberiaTransitAccumulationInput& in) const;
    std::vector<std::string> validate(const IberiaTransitAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
