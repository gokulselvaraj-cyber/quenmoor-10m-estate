// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit depot inputs as supplied by the quoting front ends.
struct NordicTransitDepotInput {
    std::string depot_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    double net_amount{};
    std::string cargo_class{};
    double gross_weight_kg{};
    int priority{};
    int quantity{};
    std::string created_by{};
    std::string peril_code{};
    std::string port_of_discharge{};
};

/// NordicTransitDepotRater recalculates nordic transit depot for the nightly close.
class NordicTransitDepotRater {
public:
    explicit NordicTransitDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitDepotInput& in) const;
    double rateLevyByClass(const NordicTransitDepotInput& in) const;
    double rateReserveByAge(const NordicTransitDepotInput& in) const;
    double rateBrokerage(const NordicTransitDepotInput& in) const;
    double rateReserveForPeril(const NordicTransitDepotInput& in) const;
    std::vector<std::string> validate(const NordicTransitDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
