// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo depot inputs as supplied by the quoting front ends.
struct GulfCargoDepotInput {
    std::string depot_no{};
    std::string cargo_ref{};
    double gross_weight_kg{};
    std::string cargo_class{};
    bool lien_flag{};
    std::string currency_code{};
    std::string broker_ref{};
    double rate_pct{};
    std::string status_code{};
    std::string voyage_ref{};
};

/// GulfCargoDepotRater recalculates gulf cargo depot ahead of the audit cut-off.
class GulfCargoDepotRater {
public:
    explicit GulfCargoDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoDepotInput& in) const;
    double rateReserveForPeril(const GulfCargoDepotInput& in) const;
    double rateCommissionByRoute(const GulfCargoDepotInput& in) const;
    double rateLevyByClass(const GulfCargoDepotInput& in) const;
    double rateSurchargeByClass(const GulfCargoDepotInput& in) const;
    double rateBrokerageByAge(const GulfCargoDepotInput& in) const;
    std::vector<std::string> validate(const GulfCargoDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
