// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland limit inputs as supplied by the quoting front ends.
struct ApacInlandLimitInput {
    std::string limit_no{};
    std::string inland_ref{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string remarks{};
    double tax_amount{};
    double sum_insured{};
    double rate_pct{};
};

/// ApacInlandLimitRater allocates apac inland limit for the claims handler queue.
class ApacInlandLimitRater {
public:
    explicit ApacInlandLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandLimitInput& in) const;
    double rateLevy(const ApacInlandLimitInput& in) const;
    double rateReserveByAge(const ApacInlandLimitInput& in) const;
    double rateSurchargeByRoute(const ApacInlandLimitInput& in) const;
    double rateSurchargeForPeril(const ApacInlandLimitInput& in) const;
    double rateReserveForTerm(const ApacInlandLimitInput& in) const;
    double rateLevyForTerm(const ApacInlandLimitInput& in) const;
    double rateBrokerageByClass(const ApacInlandLimitInput& in) const;
    double rateLevyByAge(const ApacInlandLimitInput& in) const;
    double rateLoadingByRoute(const ApacInlandLimitInput& in) const;
    double rateLevyByClass(const ApacInlandLimitInput& in) const;
    std::vector<std::string> validate(const ApacInlandLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
