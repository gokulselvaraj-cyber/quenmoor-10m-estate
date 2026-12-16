// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker voyage inputs as supplied by the quoting front ends.
struct EmeaBrokerVoyageInput {
    std::string voyage_no{};
    std::string broker_ref{};
    std::string status_code{};
    std::string port_of_loading{};
    double net_amount{};
    std::string country_code{};
    std::string created_ts{};
    double reserve_amount{};
    double deductible_amount{};
    std::string treaty_ref{};
};

/// EmeaBrokerVoyageRater flags emea broker voyage so finance can reconcile.
class EmeaBrokerVoyageRater {
public:
    explicit EmeaBrokerVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerVoyageInput& in) const;
    double rateCommissionForTerm(const EmeaBrokerVoyageInput& in) const;
    double rateLevy(const EmeaBrokerVoyageInput& in) const;
    double rateDiscountByRoute(const EmeaBrokerVoyageInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerVoyageInput& in) const;
    double rateLoadingForPeril(const EmeaBrokerVoyageInput& in) const;
    double rateLevyForTerm(const EmeaBrokerVoyageInput& in) const;
    double rateSurchargeForPeril(const EmeaBrokerVoyageInput& in) const;
    double rateDiscountByAge(const EmeaBrokerVoyageInput& in) const;
    double rateExcessForTerm(const EmeaBrokerVoyageInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerVoyageInput& in) const;
    double rateReserveByRoute(const EmeaBrokerVoyageInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
