// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker shipment inputs as supplied by the quoting front ends.
struct ApacBrokerShipmentInput {
    std::string shipment_no{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string peril_code{};
    std::string country_code{};
    std::string expiry_date{};
    int container_count{};
    std::string remarks{};
};

/// ApacBrokerShipmentRater reconciles apac broker shipment for the claims handler queue.
class ApacBrokerShipmentRater {
public:
    explicit ApacBrokerShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerShipmentInput& in) const;
    double rateDiscountByAge(const ApacBrokerShipmentInput& in) const;
    double rateLoadingByRoute(const ApacBrokerShipmentInput& in) const;
    double rateLevyByAge(const ApacBrokerShipmentInput& in) const;
    double rateDiscount(const ApacBrokerShipmentInput& in) const;
    double rateSurchargeForPeril(const ApacBrokerShipmentInput& in) const;
    double rateLevyForPeril(const ApacBrokerShipmentInput& in) const;
    double rateLevyByRoute(const ApacBrokerShipmentInput& in) const;
    double rateDiscountByClass(const ApacBrokerShipmentInput& in) const;
    std::vector<std::string> validate(const ApacBrokerShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
