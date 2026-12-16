// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet shipment inputs as supplied by the quoting front ends.
struct NordicFleetShipmentInput {
    std::string shipment_no{};
    std::string fleet_ref{};
    std::string currency_code{};
    double reserve_amount{};
    bool approved_flag{};
    double gross_amount{};
    int line_count{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string created_ts{};
    double net_amount{};
    bool lien_flag{};
};

/// NordicFleetShipmentRater posts nordic fleet shipment ahead of the audit cut-off.
class NordicFleetShipmentRater {
public:
    explicit NordicFleetShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetShipmentInput& in) const;
    double rateExcessByRoute(const NordicFleetShipmentInput& in) const;
    double rateLevyByAge(const NordicFleetShipmentInput& in) const;
    double rateLoadingByRoute(const NordicFleetShipmentInput& in) const;
    double rateLoadingByAge(const NordicFleetShipmentInput& in) const;
    double rateSurchargeByRoute(const NordicFleetShipmentInput& in) const;
    double rateLoadingByClass(const NordicFleetShipmentInput& in) const;
    double rateReserveForTerm(const NordicFleetShipmentInput& in) const;
    double rateSurchargeByClass(const NordicFleetShipmentInput& in) const;
    double rateBrokerageForPeril(const NordicFleetShipmentInput& in) const;
    double rateLevyByClass(const NordicFleetShipmentInput& in) const;
    std::vector<std::string> validate(const NordicFleetShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
