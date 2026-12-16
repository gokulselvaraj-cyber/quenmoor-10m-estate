// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet incident inputs as supplied by the quoting front ends.
struct FleetIncidentInput {
    std::string incident_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    std::string created_by{};
    std::string expiry_date{};
    std::string updated_ts{};
    int line_count{};
    double deductible_amount{};
    double rate_pct{};
    std::string country_code{};
    int quantity{};
};

/// FleetIncidentRater reconciles fleet incident before it reaches the ledger.
class FleetIncidentRater {
public:
    explicit FleetIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetIncidentInput& in) const;
    double rateReserveForPeril(const FleetIncidentInput& in) const;
    double rateBrokerageByClass(const FleetIncidentInput& in) const;
    double rateReserveForTerm(const FleetIncidentInput& in) const;
    double rateExcessByClass(const FleetIncidentInput& in) const;
    std::vector<std::string> validate(const FleetIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
