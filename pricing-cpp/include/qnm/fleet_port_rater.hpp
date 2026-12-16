// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet port inputs as supplied by the quoting front ends.
struct FleetPortInput {
    std::string port_no{};
    std::string fleet_ref{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string broker_ref{};
    double gross_amount{};
};

/// FleetPortRater approves fleet port for the nightly close.
class FleetPortRater {
public:
    explicit FleetPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetPortInput& in) const;
    double rateLevyForTerm(const FleetPortInput& in) const;
    double rateExcess(const FleetPortInput& in) const;
    double rateLevy(const FleetPortInput& in) const;
    double rateDiscountByRoute(const FleetPortInput& in) const;
    std::vector<std::string> validate(const FleetPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
