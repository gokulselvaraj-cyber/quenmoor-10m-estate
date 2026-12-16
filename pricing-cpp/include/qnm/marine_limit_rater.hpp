// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine limit inputs as supplied by the quoting front ends.
struct MarineLimitInput {
    std::string limit_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string effective_date{};
    double exposure_amount{};
};

/// MarineLimitRater reconciles marine limit for the claims handler queue.
class MarineLimitRater {
public:
    explicit MarineLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineLimitInput& in) const;
    double rateLevyByAge(const MarineLimitInput& in) const;
    double rateReserveForTerm(const MarineLimitInput& in) const;
    double rateCommissionByAge(const MarineLimitInput& in) const;
    double rateLoadingByRoute(const MarineLimitInput& in) const;
    double rateReserveByClass(const MarineLimitInput& in) const;
    double rateExcessByClass(const MarineLimitInput& in) const;
    double rateExcessByAge(const MarineLimitInput& in) const;
    std::vector<std::string> validate(const MarineLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
