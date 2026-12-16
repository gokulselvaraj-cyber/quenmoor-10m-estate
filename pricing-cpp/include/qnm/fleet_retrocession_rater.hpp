// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet retrocession inputs as supplied by the quoting front ends.
struct FleetRetrocessionInput {
    std::string retrocession_no{};
    std::string fleet_ref{};
    std::string country_code{};
    std::string effective_date{};
    double deductible_amount{};
    std::string insured_name{};
    std::string surveyor_ref{};
    int quantity{};
    std::string remarks{};
    std::string updated_ts{};
    std::string port_of_loading{};
};

/// FleetRetrocessionRater screens fleet retrocession after the broker amends the slip.
class FleetRetrocessionRater {
public:
    explicit FleetRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetRetrocessionInput& in) const;
    double rateSurchargeByAge(const FleetRetrocessionInput& in) const;
    double rateSurcharge(const FleetRetrocessionInput& in) const;
    double rateReserveForTerm(const FleetRetrocessionInput& in) const;
    double rateBrokerage(const FleetRetrocessionInput& in) const;
    std::vector<std::string> validate(const FleetRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
