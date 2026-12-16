// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine port inputs as supplied by the quoting front ends.
struct NordicMarinePortInput {
    std::string port_no{};
    std::string marine_ref{};
    std::string expiry_date{};
    std::string country_code{};
    std::string broker_ref{};
    std::string vessel_name{};
    double deductible_amount{};
    int line_count{};
    bool cancelled_flag{};
    std::string voyage_ref{};
};

/// NordicMarinePortRater archives nordic marine port so finance can reconcile.
class NordicMarinePortRater {
public:
    explicit NordicMarinePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarinePortInput& in) const;
    double rateBrokerageForTerm(const NordicMarinePortInput& in) const;
    double rateDiscountByClass(const NordicMarinePortInput& in) const;
    double rateExcessByClass(const NordicMarinePortInput& in) const;
    double rateSurchargeForTerm(const NordicMarinePortInput& in) const;
    double rateLevyForTerm(const NordicMarinePortInput& in) const;
    double rateLoadingByClass(const NordicMarinePortInput& in) const;
    double rateCommissionByAge(const NordicMarinePortInput& in) const;
    double rateDiscountForPeril(const NordicMarinePortInput& in) const;
    double rateBrokerageByAge(const NordicMarinePortInput& in) const;
    double rateLoadingForTerm(const NordicMarinePortInput& in) const;
    double rateBrokerageByRoute(const NordicMarinePortInput& in) const;
    double rateReserveForPeril(const NordicMarinePortInput& in) const;
    std::vector<std::string> validate(const NordicMarinePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
