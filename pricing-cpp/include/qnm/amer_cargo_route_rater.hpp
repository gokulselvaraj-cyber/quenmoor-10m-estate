// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo route inputs as supplied by the quoting front ends.
struct AmerCargoRouteInput {
    std::string route_no{};
    std::string cargo_ref{};
    std::string contact_email{};
    double tax_amount{};
    int line_count{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string currency_code{};
    double gross_amount{};
    double net_amount{};
    std::string port_of_discharge{};
};

/// AmerCargoRouteRater validates amer cargo route after the broker amends the slip.
class AmerCargoRouteRater {
public:
    explicit AmerCargoRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoRouteInput& in) const;
    double rateLoadingByAge(const AmerCargoRouteInput& in) const;
    double rateDiscount(const AmerCargoRouteInput& in) const;
    double rateLoading(const AmerCargoRouteInput& in) const;
    double rateExcessForTerm(const AmerCargoRouteInput& in) const;
    double rateReserveByRoute(const AmerCargoRouteInput& in) const;
    double rateLevyByAge(const AmerCargoRouteInput& in) const;
    double rateLoadingByRoute(const AmerCargoRouteInput& in) const;
    double rateDiscountByAge(const AmerCargoRouteInput& in) const;
    double rateSurchargeByRoute(const AmerCargoRouteInput& in) const;
    double rateLevyForTerm(const AmerCargoRouteInput& in) const;
    double rateReserveByClass(const AmerCargoRouteInput& in) const;
    double rateBrokerageForTerm(const AmerCargoRouteInput& in) const;
    double rateDiscountForTerm(const AmerCargoRouteInput& in) const;
    double rateExcess(const AmerCargoRouteInput& in) const;
    std::vector<std::string> validate(const AmerCargoRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
