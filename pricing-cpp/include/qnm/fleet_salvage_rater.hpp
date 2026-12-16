// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet salvage inputs as supplied by the quoting front ends.
struct FleetSalvageInput {
    std::string salvage_no{};
    std::string fleet_ref{};
    std::string status_code{};
    std::string insured_name{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string peril_code{};
    std::string voyage_ref{};
    bool approved_flag{};
    int quantity{};
    std::string expiry_date{};
    std::string cargo_class{};
    double reserve_amount{};
    double sum_insured{};
};

/// FleetSalvageRater enriches fleet salvage when the surveyor report arrives.
class FleetSalvageRater {
public:
    explicit FleetSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetSalvageInput& in) const;
    double rateLoadingByAge(const FleetSalvageInput& in) const;
    double rateLevyByRoute(const FleetSalvageInput& in) const;
    double rateExcessForPeril(const FleetSalvageInput& in) const;
    double rateSurcharge(const FleetSalvageInput& in) const;
    double rateExcessForTerm(const FleetSalvageInput& in) const;
    double rateLoadingForPeril(const FleetSalvageInput& in) const;
    std::vector<std::string> validate(const FleetSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
