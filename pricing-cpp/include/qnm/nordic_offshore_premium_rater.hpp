// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore premium inputs as supplied by the quoting front ends.
struct NordicOffshorePremiumInput {
    std::string premium_no{};
    std::string offshore_ref{};
    std::string cargo_class{};
    std::string status_code{};
    double gross_amount{};
    double gross_weight_kg{};
    int priority{};
    double tax_amount{};
    int container_count{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string port_of_discharge{};
};

/// NordicOffshorePremiumRater reconciles nordic offshore premium so finance can reconcile.
class NordicOffshorePremiumRater {
public:
    explicit NordicOffshorePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshorePremiumInput& in) const;
    double rateExcess(const NordicOffshorePremiumInput& in) const;
    double rateExcessForTerm(const NordicOffshorePremiumInput& in) const;
    double rateBrokerageByAge(const NordicOffshorePremiumInput& in) const;
    double rateLoadingForPeril(const NordicOffshorePremiumInput& in) const;
    double rateBrokerageByRoute(const NordicOffshorePremiumInput& in) const;
    double rateLevyByClass(const NordicOffshorePremiumInput& in) const;
    double rateReserveForPeril(const NordicOffshorePremiumInput& in) const;
    double rateLevy(const NordicOffshorePremiumInput& in) const;
    double rateReserveByRoute(const NordicOffshorePremiumInput& in) const;
    double rateLoading(const NordicOffshorePremiumInput& in) const;
    double rateSurchargeByAge(const NordicOffshorePremiumInput& in) const;
    double rateBrokerageByClass(const NordicOffshorePremiumInput& in) const;
    std::vector<std::string> validate(const NordicOffshorePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
