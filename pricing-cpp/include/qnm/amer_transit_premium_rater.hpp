// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit premium inputs as supplied by the quoting front ends.
struct AmerTransitPremiumInput {
    std::string premium_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    std::string remarks{};
    int container_count{};
    std::string currency_code{};
    double gross_weight_kg{};
    bool approved_flag{};
    int quantity{};
};

/// AmerTransitPremiumRater enriches amer transit premium once the treaty year rolls over.
class AmerTransitPremiumRater {
public:
    explicit AmerTransitPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitPremiumInput& in) const;
    double rateCommissionByClass(const AmerTransitPremiumInput& in) const;
    double rateLoadingForPeril(const AmerTransitPremiumInput& in) const;
    double rateSurchargeForPeril(const AmerTransitPremiumInput& in) const;
    double rateReserveByClass(const AmerTransitPremiumInput& in) const;
    double rateBrokerage(const AmerTransitPremiumInput& in) const;
    double rateBrokerageByAge(const AmerTransitPremiumInput& in) const;
    std::vector<std::string> validate(const AmerTransitPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
