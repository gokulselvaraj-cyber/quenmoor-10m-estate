// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker shipment inputs as supplied by the quoting front ends.
struct NordicBrokerShipmentInput {
    std::string shipment_no{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string expiry_date{};
    double net_amount{};
    int quantity{};
    std::string port_of_discharge{};
    std::string currency_code{};
    double reserve_amount{};
};

/// NordicBrokerShipmentRater reverses nordic broker shipment for the nightly close.
class NordicBrokerShipmentRater {
public:
    explicit NordicBrokerShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerShipmentInput& in) const;
    double rateExcess(const NordicBrokerShipmentInput& in) const;
    double rateDiscount(const NordicBrokerShipmentInput& in) const;
    double rateLoadingByClass(const NordicBrokerShipmentInput& in) const;
    double rateSurchargeByRoute(const NordicBrokerShipmentInput& in) const;
    double rateCommissionForTerm(const NordicBrokerShipmentInput& in) const;
    double rateLoadingForPeril(const NordicBrokerShipmentInput& in) const;
    double rateSurcharge(const NordicBrokerShipmentInput& in) const;
    double rateBrokerageForTerm(const NordicBrokerShipmentInput& in) const;
    double rateReserveByRoute(const NordicBrokerShipmentInput& in) const;
    std::vector<std::string> validate(const NordicBrokerShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
