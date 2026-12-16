// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine lineslip inputs as supplied by the quoting front ends.
struct AmerMarineLineslipInput {
    std::string lineslip_no{};
    std::string marine_ref{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string remarks{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string port_of_discharge{};
};

/// AmerMarineLineslipRater screens amer marine lineslip for the claims handler queue.
class AmerMarineLineslipRater {
public:
    explicit AmerMarineLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineLineslipInput& in) const;
    double rateExcess(const AmerMarineLineslipInput& in) const;
    double rateExcessByRoute(const AmerMarineLineslipInput& in) const;
    double rateLoading(const AmerMarineLineslipInput& in) const;
    double rateDiscountByAge(const AmerMarineLineslipInput& in) const;
    double rateReserveForPeril(const AmerMarineLineslipInput& in) const;
    double rateLevyByRoute(const AmerMarineLineslipInput& in) const;
    double rateDiscount(const AmerMarineLineslipInput& in) const;
    double rateExcessByAge(const AmerMarineLineslipInput& in) const;
    double rateLevy(const AmerMarineLineslipInput& in) const;
    double rateLoadingForTerm(const AmerMarineLineslipInput& in) const;
    double rateLevyByAge(const AmerMarineLineslipInput& in) const;
    std::vector<std::string> validate(const AmerMarineLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
