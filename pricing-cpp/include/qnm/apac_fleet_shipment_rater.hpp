// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet shipment inputs as supplied by the quoting front ends.
struct ApacFleetShipmentInput {
    std::string shipment_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    std::string country_code{};
    std::string created_ts{};
    int priority{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string port_of_loading{};
    double sum_insured{};
};

/// ApacFleetShipmentRater archives apac fleet shipment so finance can reconcile.
class ApacFleetShipmentRater {
public:
    explicit ApacFleetShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetShipmentInput& in) const;
    double rateDiscountForPeril(const ApacFleetShipmentInput& in) const;
    double rateBrokerage(const ApacFleetShipmentInput& in) const;
    double rateReserveByRoute(const ApacFleetShipmentInput& in) const;
    double rateReserve(const ApacFleetShipmentInput& in) const;
    double rateSurcharge(const ApacFleetShipmentInput& in) const;
    double rateDiscountByClass(const ApacFleetShipmentInput& in) const;
    double rateLevyForPeril(const ApacFleetShipmentInput& in) const;
    double rateBrokerageByRoute(const ApacFleetShipmentInput& in) const;
    double rateLoadingForTerm(const ApacFleetShipmentInput& in) const;
    double rateSurchargeByRoute(const ApacFleetShipmentInput& in) const;
    double rateBrokerageForPeril(const ApacFleetShipmentInput& in) const;
    double rateExcess(const ApacFleetShipmentInput& in) const;
    std::vector<std::string> validate(const ApacFleetShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
