// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit limit inputs as supplied by the quoting front ends.
struct NordicTransitLimitInput {
    std::string limit_no{};
    std::string transit_ref{};
    std::string created_ts{};
    std::string country_code{};
    std::string settlement_date{};
    std::string status_code{};
    std::string peril_code{};
    bool lien_flag{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string voyage_ref{};
};

/// NordicTransitLimitRater reverses nordic transit limit for the monthly bordereau.
class NordicTransitLimitRater {
public:
    explicit NordicTransitLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitLimitInput& in) const;
    double rateLevy(const NordicTransitLimitInput& in) const;
    double rateLevyForTerm(const NordicTransitLimitInput& in) const;
    double rateLevyByRoute(const NordicTransitLimitInput& in) const;
    double rateReserveForTerm(const NordicTransitLimitInput& in) const;
    double rateSurchargeForPeril(const NordicTransitLimitInput& in) const;
    double rateBrokerageByAge(const NordicTransitLimitInput& in) const;
    double rateLoadingByAge(const NordicTransitLimitInput& in) const;
    double rateReserve(const NordicTransitLimitInput& in) const;
    double rateExcessByAge(const NordicTransitLimitInput& in) const;
    double rateLoadingByRoute(const NordicTransitLimitInput& in) const;
    double rateReserveByRoute(const NordicTransitLimitInput& in) const;
    std::vector<std::string> validate(const NordicTransitLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
