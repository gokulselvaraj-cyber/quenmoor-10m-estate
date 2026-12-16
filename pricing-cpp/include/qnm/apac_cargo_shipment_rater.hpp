// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo shipment inputs as supplied by the quoting front ends.
struct ApacCargoShipmentInput {
    std::string shipment_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string port_of_discharge{};
    std::string insured_name{};
    int quantity{};
    double gross_amount{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string updated_ts{};
    int container_count{};
};

/// ApacCargoShipmentRater reconciles apac cargo shipment before it reaches the ledger.
class ApacCargoShipmentRater {
public:
    explicit ApacCargoShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoShipmentInput& in) const;
    double rateLoadingForPeril(const ApacCargoShipmentInput& in) const;
    double rateExcessByRoute(const ApacCargoShipmentInput& in) const;
    double rateCommissionByRoute(const ApacCargoShipmentInput& in) const;
    double rateDiscountByClass(const ApacCargoShipmentInput& in) const;
    std::vector<std::string> validate(const ApacCargoShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
