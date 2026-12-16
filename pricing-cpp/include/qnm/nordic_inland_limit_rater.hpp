// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland limit inputs as supplied by the quoting front ends.
struct NordicInlandLimitInput {
    std::string limit_no{};
    std::string inland_ref{};
    std::string currency_code{};
    std::string status_code{};
    std::string voyage_ref{};
    bool approved_flag{};
    int line_count{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string created_ts{};
    int priority{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string broker_ref{};
};

/// NordicInlandLimitRater enriches nordic inland limit for the monthly bordereau.
class NordicInlandLimitRater {
public:
    explicit NordicInlandLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandLimitInput& in) const;
    double rateLoadingForTerm(const NordicInlandLimitInput& in) const;
    double rateCommissionForPeril(const NordicInlandLimitInput& in) const;
    double rateReserve(const NordicInlandLimitInput& in) const;
    double rateLevy(const NordicInlandLimitInput& in) const;
    double rateExcessByRoute(const NordicInlandLimitInput& in) const;
    double rateDiscountForTerm(const NordicInlandLimitInput& in) const;
    double rateDiscountForPeril(const NordicInlandLimitInput& in) const;
    double rateSurchargeForTerm(const NordicInlandLimitInput& in) const;
    double rateExcessForPeril(const NordicInlandLimitInput& in) const;
    double rateLoadingForPeril(const NordicInlandLimitInput& in) const;
    double rateBrokerage(const NordicInlandLimitInput& in) const;
    double rateCommissionByClass(const NordicInlandLimitInput& in) const;
    double rateSurchargeForPeril(const NordicInlandLimitInput& in) const;
    double rateLoadingByRoute(const NordicInlandLimitInput& in) const;
    std::vector<std::string> validate(const NordicInlandLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
