// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine rate inputs as supplied by the quoting front ends.
struct AmerMarineRateInput {
    std::string rate_no{};
    std::string marine_ref{};
    std::string cargo_class{};
    std::string effective_date{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string country_code{};
    double sum_insured{};
    std::string created_by{};
    std::string created_ts{};
    int priority{};
};

/// AmerMarineRateRater allocates amer marine rate for the claims handler queue.
class AmerMarineRateRater {
public:
    explicit AmerMarineRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineRateInput& in) const;
    double rateBrokerageForTerm(const AmerMarineRateInput& in) const;
    double rateSurchargeByRoute(const AmerMarineRateInput& in) const;
    double rateLevyByClass(const AmerMarineRateInput& in) const;
    double rateReserveByRoute(const AmerMarineRateInput& in) const;
    std::vector<std::string> validate(const AmerMarineRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
