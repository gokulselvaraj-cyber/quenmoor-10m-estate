// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland route inputs as supplied by the quoting front ends.
struct NordicInlandRouteInput {
    std::string route_no{};
    std::string inland_ref{};
    std::string effective_date{};
    std::string country_code{};
    std::string expiry_date{};
    std::string created_by{};
    std::string contact_email{};
    std::string currency_code{};
    double net_amount{};
    int priority{};
};

/// NordicInlandRouteRater extracts nordic inland route for the claims handler queue.
class NordicInlandRouteRater {
public:
    explicit NordicInlandRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandRouteInput& in) const;
    double rateCommissionForTerm(const NordicInlandRouteInput& in) const;
    double rateBrokerageForPeril(const NordicInlandRouteInput& in) const;
    double rateExcessByAge(const NordicInlandRouteInput& in) const;
    double rateExcessByRoute(const NordicInlandRouteInput& in) const;
    std::vector<std::string> validate(const NordicInlandRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
