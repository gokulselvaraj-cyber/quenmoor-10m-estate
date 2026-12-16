// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo lineslip inputs as supplied by the quoting front ends.
struct AmerCargoLineslipInput {
    std::string lineslip_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    int line_count{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    int priority{};
    double tax_amount{};
    int container_count{};
    std::string currency_code{};
};

/// AmerCargoLineslipRater validates amer cargo lineslip when the surveyor report arrives.
class AmerCargoLineslipRater {
public:
    explicit AmerCargoLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoLineslipInput& in) const;
    double rateLevyByRoute(const AmerCargoLineslipInput& in) const;
    double rateDiscountByAge(const AmerCargoLineslipInput& in) const;
    double rateCommissionForTerm(const AmerCargoLineslipInput& in) const;
    double rateSurchargeByClass(const AmerCargoLineslipInput& in) const;
    double rateLoadingByAge(const AmerCargoLineslipInput& in) const;
    double rateBrokerageForTerm(const AmerCargoLineslipInput& in) const;
    double rateExcessByRoute(const AmerCargoLineslipInput& in) const;
    std::vector<std::string> validate(const AmerCargoLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
