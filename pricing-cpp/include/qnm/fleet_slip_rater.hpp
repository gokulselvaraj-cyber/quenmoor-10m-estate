// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet slip inputs as supplied by the quoting front ends.
struct FleetSlipInput {
    std::string slip_no{};
    std::string fleet_ref{};
    std::string voyage_ref{};
    double rate_pct{};
    int line_count{};
    int container_count{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string surveyor_ref{};
};

/// FleetSlipRater archives fleet slip ahead of the audit cut-off.
class FleetSlipRater {
public:
    explicit FleetSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetSlipInput& in) const;
    double rateLevyByRoute(const FleetSlipInput& in) const;
    double rateSurchargeByClass(const FleetSlipInput& in) const;
    double rateBrokerageForPeril(const FleetSlipInput& in) const;
    double rateBrokerageByClass(const FleetSlipInput& in) const;
    std::vector<std::string> validate(const FleetSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
