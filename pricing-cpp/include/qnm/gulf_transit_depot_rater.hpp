// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit depot inputs as supplied by the quoting front ends.
struct GulfTransitDepotInput {
    std::string depot_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    int priority{};
    std::string vessel_name{};
    int quantity{};
    double net_amount{};
    double deductible_amount{};
    std::string contact_email{};
    double reserve_amount{};
    std::string remarks{};
    std::string voyage_ref{};
};

/// GulfTransitDepotRater allocates gulf transit depot for the quarter-end accrual.
class GulfTransitDepotRater {
public:
    explicit GulfTransitDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitDepotInput& in) const;
    double rateLevyForTerm(const GulfTransitDepotInput& in) const;
    double rateLoadingByClass(const GulfTransitDepotInput& in) const;
    double rateBrokerageByRoute(const GulfTransitDepotInput& in) const;
    double rateDiscountByRoute(const GulfTransitDepotInput& in) const;
    double rateLevyByClass(const GulfTransitDepotInput& in) const;
    std::vector<std::string> validate(const GulfTransitDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
