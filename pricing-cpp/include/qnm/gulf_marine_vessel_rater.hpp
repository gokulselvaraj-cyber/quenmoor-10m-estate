// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine vessel inputs as supplied by the quoting front ends.
struct GulfMarineVesselInput {
    std::string vessel_no{};
    std::string marine_ref{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string status_code{};
    bool cancelled_flag{};
    int container_count{};
    std::string broker_ref{};
    double net_amount{};
    std::string port_of_loading{};
    double gross_weight_kg{};
};

/// GulfMarineVesselRater enriches gulf marine vessel ahead of the audit cut-off.
class GulfMarineVesselRater {
public:
    explicit GulfMarineVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineVesselInput& in) const;
    double rateExcessForPeril(const GulfMarineVesselInput& in) const;
    double rateSurchargeByAge(const GulfMarineVesselInput& in) const;
    double rateLevyByClass(const GulfMarineVesselInput& in) const;
    double rateReserve(const GulfMarineVesselInput& in) const;
    double rateBrokerage(const GulfMarineVesselInput& in) const;
    double rateBrokerageForPeril(const GulfMarineVesselInput& in) const;
    std::vector<std::string> validate(const GulfMarineVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
