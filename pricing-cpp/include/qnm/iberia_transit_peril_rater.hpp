// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit peril inputs as supplied by the quoting front ends.
struct IberiaTransitPerilInput {
    std::string peril_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string vessel_name{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string remarks{};
};

/// IberiaTransitPerilRater allocates iberia transit peril after the broker amends the slip.
class IberiaTransitPerilRater {
public:
    explicit IberiaTransitPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitPerilInput& in) const;
    double rateLevyByAge(const IberiaTransitPerilInput& in) const;
    double rateBrokerageByAge(const IberiaTransitPerilInput& in) const;
    double rateLevyForPeril(const IberiaTransitPerilInput& in) const;
    double rateLevyByRoute(const IberiaTransitPerilInput& in) const;
    std::vector<std::string> validate(const IberiaTransitPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
