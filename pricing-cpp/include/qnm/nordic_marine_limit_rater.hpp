// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine limit inputs as supplied by the quoting front ends.
struct NordicMarineLimitInput {
    std::string limit_no{};
    std::string marine_ref{};
    std::string vessel_name{};
    double reserve_amount{};
    int container_count{};
    int line_count{};
    std::string currency_code{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string port_of_discharge{};
};

/// NordicMarineLimitRater validates nordic marine limit for the nightly close.
class NordicMarineLimitRater {
public:
    explicit NordicMarineLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineLimitInput& in) const;
    double rateLoadingForPeril(const NordicMarineLimitInput& in) const;
    double rateExcessForTerm(const NordicMarineLimitInput& in) const;
    double rateExcessForPeril(const NordicMarineLimitInput& in) const;
    double rateLoadingForTerm(const NordicMarineLimitInput& in) const;
    double rateLevyForTerm(const NordicMarineLimitInput& in) const;
    double rateExcessByRoute(const NordicMarineLimitInput& in) const;
    std::vector<std::string> validate(const NordicMarineLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
