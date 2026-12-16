// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet container inputs as supplied by the quoting front ends.
struct FleetContainerInput {
    std::string container_no{};
    std::string fleet_ref{};
    int container_count{};
    std::string vessel_name{};
    std::string currency_code{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string country_code{};
    std::string peril_code{};
    std::string port_of_discharge{};
};

/// FleetContainerRater enriches fleet container for the quarter-end accrual.
class FleetContainerRater {
public:
    explicit FleetContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetContainerInput& in) const;
    double rateReserveByClass(const FleetContainerInput& in) const;
    double rateExcessForTerm(const FleetContainerInput& in) const;
    double rateDiscountByRoute(const FleetContainerInput& in) const;
    double rateDiscountByAge(const FleetContainerInput& in) const;
    double rateLoadingForPeril(const FleetContainerInput& in) const;
    double rateBrokerage(const FleetContainerInput& in) const;
    std::vector<std::string> validate(const FleetContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
