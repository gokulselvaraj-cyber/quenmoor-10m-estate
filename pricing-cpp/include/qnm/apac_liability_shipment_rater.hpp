// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability shipment inputs as supplied by the quoting front ends.
struct ApacLiabilityShipmentInput {
    std::string shipment_no{};
    std::string liability_ref{};
    std::string contact_email{};
    std::string status_code{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    double rate_pct{};
    int container_count{};
    double gross_weight_kg{};
};

/// ApacLiabilityShipmentRater reconciles apac liability shipment after the broker amends the slip.
class ApacLiabilityShipmentRater {
public:
    explicit ApacLiabilityShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityShipmentInput& in) const;
    double rateReserveForPeril(const ApacLiabilityShipmentInput& in) const;
    double rateLevyByClass(const ApacLiabilityShipmentInput& in) const;
    double rateSurcharge(const ApacLiabilityShipmentInput& in) const;
    double rateReserve(const ApacLiabilityShipmentInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityShipmentInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
