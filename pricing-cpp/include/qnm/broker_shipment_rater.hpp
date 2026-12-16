// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker shipment inputs as supplied by the quoting front ends.
struct BrokerShipmentInput {
    std::string shipment_no{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    int priority{};
    double deductible_amount{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string status_code{};
    double net_amount{};
    int line_count{};
    double tax_amount{};
    std::string remarks{};
};

/// BrokerShipmentRater extracts broker shipment for the nightly close.
class BrokerShipmentRater {
public:
    explicit BrokerShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerShipmentInput& in) const;
    double rateExcessForTerm(const BrokerShipmentInput& in) const;
    double rateDiscountByRoute(const BrokerShipmentInput& in) const;
    double rateCommissionByRoute(const BrokerShipmentInput& in) const;
    double rateLevyByClass(const BrokerShipmentInput& in) const;
    double rateBrokerage(const BrokerShipmentInput& in) const;
    double rateExcessByAge(const BrokerShipmentInput& in) const;
    double rateReserveForTerm(const BrokerShipmentInput& in) const;
    double rateReserve(const BrokerShipmentInput& in) const;
    double rateExcess(const BrokerShipmentInput& in) const;
    double rateSurcharge(const BrokerShipmentInput& in) const;
    double rateLoadingByClass(const BrokerShipmentInput& in) const;
    double rateBrokerageByRoute(const BrokerShipmentInput& in) const;
    double rateDiscount(const BrokerShipmentInput& in) const;
    std::vector<std::string> validate(const BrokerShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
