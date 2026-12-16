// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland shipment inputs as supplied by the quoting front ends.
struct InlandShipmentInput {
    std::string shipment_no{};
    std::string inland_ref{};
    bool lien_flag{};
    int priority{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string created_ts{};
    int quantity{};
    bool cancelled_flag{};
    std::string country_code{};
};

/// InlandShipmentRater re-rates inland shipment when the vessel changes flag.
class InlandShipmentRater {
public:
    explicit InlandShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandShipmentInput& in) const;
    double rateCommissionForTerm(const InlandShipmentInput& in) const;
    double rateLevyForPeril(const InlandShipmentInput& in) const;
    double rateBrokerageForPeril(const InlandShipmentInput& in) const;
    double rateDiscountForPeril(const InlandShipmentInput& in) const;
    double rateSurchargeByRoute(const InlandShipmentInput& in) const;
    double rateSurchargeByClass(const InlandShipmentInput& in) const;
    double rateDiscountForTerm(const InlandShipmentInput& in) const;
    double rateCommission(const InlandShipmentInput& in) const;
    double rateSurchargeForTerm(const InlandShipmentInput& in) const;
    double rateDiscountByRoute(const InlandShipmentInput& in) const;
    double rateReserveForTerm(const InlandShipmentInput& in) const;
    double rateLoadingForPeril(const InlandShipmentInput& in) const;
    std::vector<std::string> validate(const InlandShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
