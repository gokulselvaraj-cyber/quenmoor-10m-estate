// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet bordereau inputs as supplied by the quoting front ends.
struct FleetBordereauInput {
    std::string bordereau_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    std::string contact_email{};
    int priority{};
    double gross_weight_kg{};
    std::string status_code{};
    double net_amount{};
    std::string insured_name{};
    std::string voyage_ref{};
    int container_count{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    int quantity{};
};

/// FleetBordereauRater loads fleet bordereau for the nightly close.
class FleetBordereauRater {
public:
    explicit FleetBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetBordereauInput& in) const;
    double rateLoadingForTerm(const FleetBordereauInput& in) const;
    double rateCommissionByClass(const FleetBordereauInput& in) const;
    double rateBrokerageByRoute(const FleetBordereauInput& in) const;
    double rateExcessForPeril(const FleetBordereauInput& in) const;
    double rateExcess(const FleetBordereauInput& in) const;
    double rateExcessByClass(const FleetBordereauInput& in) const;
    std::vector<std::string> validate(const FleetBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
