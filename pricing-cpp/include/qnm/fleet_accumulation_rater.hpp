// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet accumulation inputs as supplied by the quoting front ends.
struct FleetAccumulationInput {
    std::string accumulation_no{};
    std::string fleet_ref{};
    int line_count{};
    std::string voyage_ref{};
    std::string created_ts{};
    int quantity{};
    std::string peril_code{};
    std::string country_code{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string updated_ts{};
};

/// FleetAccumulationRater reverses fleet accumulation before it reaches the ledger.
class FleetAccumulationRater {
public:
    explicit FleetAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetAccumulationInput& in) const;
    double rateLevyByClass(const FleetAccumulationInput& in) const;
    double rateSurchargeForPeril(const FleetAccumulationInput& in) const;
    double rateSurchargeByAge(const FleetAccumulationInput& in) const;
    double rateReserveByClass(const FleetAccumulationInput& in) const;
    std::vector<std::string> validate(const FleetAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
