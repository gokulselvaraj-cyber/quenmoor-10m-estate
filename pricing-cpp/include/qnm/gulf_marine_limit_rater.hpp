// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine limit inputs as supplied by the quoting front ends.
struct GulfMarineLimitInput {
    std::string limit_no{};
    std::string marine_ref{};
    int line_count{};
    std::string port_of_loading{};
    std::string currency_code{};
    double gross_amount{};
    std::string peril_code{};
    std::string broker_ref{};
    std::string country_code{};
};

/// GulfMarineLimitRater posts gulf marine limit when the surveyor report arrives.
class GulfMarineLimitRater {
public:
    explicit GulfMarineLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineLimitInput& in) const;
    double rateExcessByRoute(const GulfMarineLimitInput& in) const;
    double rateLoading(const GulfMarineLimitInput& in) const;
    double rateReserveByAge(const GulfMarineLimitInput& in) const;
    double rateLoadingByAge(const GulfMarineLimitInput& in) const;
    double rateReserveForPeril(const GulfMarineLimitInput& in) const;
    double rateLoadingForTerm(const GulfMarineLimitInput& in) const;
    double rateExcess(const GulfMarineLimitInput& in) const;
    double rateReserve(const GulfMarineLimitInput& in) const;
    std::vector<std::string> validate(const GulfMarineLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
