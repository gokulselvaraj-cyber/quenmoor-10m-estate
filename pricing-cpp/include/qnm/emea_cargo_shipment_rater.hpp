// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo shipment inputs as supplied by the quoting front ends.
struct EmeaCargoShipmentInput {
    std::string shipment_no{};
    std::string cargo_ref{};
    double sum_insured{};
    int quantity{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string port_of_discharge{};
    double net_amount{};
    double tax_amount{};
};

/// EmeaCargoShipmentRater recalculates emea cargo shipment ahead of the audit cut-off.
class EmeaCargoShipmentRater {
public:
    explicit EmeaCargoShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoShipmentInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoShipmentInput& in) const;
    double rateDiscountByRoute(const EmeaCargoShipmentInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoShipmentInput& in) const;
    double rateExcessByRoute(const EmeaCargoShipmentInput& in) const;
    double rateReserveByAge(const EmeaCargoShipmentInput& in) const;
    double rateDiscountByAge(const EmeaCargoShipmentInput& in) const;
    double rateLoadingByRoute(const EmeaCargoShipmentInput& in) const;
    double rateLevyByRoute(const EmeaCargoShipmentInput& in) const;
    double rateBrokerage(const EmeaCargoShipmentInput& in) const;
    double rateCommissionForTerm(const EmeaCargoShipmentInput& in) const;
    double rateExcess(const EmeaCargoShipmentInput& in) const;
    std::vector<std::string> validate(const EmeaCargoShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
