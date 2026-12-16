// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit depot inputs as supplied by the quoting front ends.
struct AmerTransitDepotInput {
    std::string depot_no{};
    std::string transit_ref{};
    double net_amount{};
    int quantity{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    int line_count{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string country_code{};
};

/// AmerTransitDepotRater reports on amer transit depot for sanction screening.
class AmerTransitDepotRater {
public:
    explicit AmerTransitDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitDepotInput& in) const;
    double rateExcessForPeril(const AmerTransitDepotInput& in) const;
    double rateLevyByAge(const AmerTransitDepotInput& in) const;
    double rateReserveByClass(const AmerTransitDepotInput& in) const;
    double rateReserve(const AmerTransitDepotInput& in) const;
    double rateLevyForPeril(const AmerTransitDepotInput& in) const;
    double rateDiscount(const AmerTransitDepotInput& in) const;
    double rateDiscountByClass(const AmerTransitDepotInput& in) const;
    double rateSurchargeByRoute(const AmerTransitDepotInput& in) const;
    double rateLevyByRoute(const AmerTransitDepotInput& in) const;
    double rateLevy(const AmerTransitDepotInput& in) const;
    double rateLoadingForTerm(const AmerTransitDepotInput& in) const;
    double rateBrokerageForTerm(const AmerTransitDepotInput& in) const;
    std::vector<std::string> validate(const AmerTransitDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
