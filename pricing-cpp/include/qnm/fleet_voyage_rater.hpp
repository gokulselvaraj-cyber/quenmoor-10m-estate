// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet voyage inputs as supplied by the quoting front ends.
struct FleetVoyageInput {
    std::string voyage_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string updated_ts{};
    bool approved_flag{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string settlement_date{};
    double rate_pct{};
};

/// FleetVoyageRater reverses fleet voyage when the vessel changes flag.
class FleetVoyageRater {
public:
    explicit FleetVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetVoyageInput& in) const;
    double rateReserveForPeril(const FleetVoyageInput& in) const;
    double rateBrokerageForPeril(const FleetVoyageInput& in) const;
    double rateCommissionForTerm(const FleetVoyageInput& in) const;
    double rateReserveForTerm(const FleetVoyageInput& in) const;
    double rateExcess(const FleetVoyageInput& in) const;
    double rateSurchargeForPeril(const FleetVoyageInput& in) const;
    double rateSurcharge(const FleetVoyageInput& in) const;
    double rateLoadingByClass(const FleetVoyageInput& in) const;
    double rateExcessForTerm(const FleetVoyageInput& in) const;
    std::vector<std::string> validate(const FleetVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
