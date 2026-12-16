// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit premium inputs as supplied by the quoting front ends.
struct IberiaTransitPremiumInput {
    std::string premium_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    int container_count{};
    std::string insured_name{};
    std::string port_of_loading{};
    int quantity{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    bool approved_flag{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string currency_code{};
};

/// IberiaTransitPremiumRater re-rates iberia transit premium for the nightly close.
class IberiaTransitPremiumRater {
public:
    explicit IberiaTransitPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitPremiumInput& in) const;
    double rateLevyForPeril(const IberiaTransitPremiumInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitPremiumInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitPremiumInput& in) const;
    double rateExcessByRoute(const IberiaTransitPremiumInput& in) const;
    double rateLevyByAge(const IberiaTransitPremiumInput& in) const;
    double rateExcessByClass(const IberiaTransitPremiumInput& in) const;
    double rateDiscountForTerm(const IberiaTransitPremiumInput& in) const;
    double rateLevy(const IberiaTransitPremiumInput& in) const;
    std::vector<std::string> validate(const IberiaTransitPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
