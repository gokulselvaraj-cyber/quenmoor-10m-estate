// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland shipment inputs as supplied by the quoting front ends.
struct AmerInlandShipmentInput {
    std::string shipment_no{};
    std::string inland_ref{};
    double rate_pct{};
    std::string peril_code{};
    int line_count{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string remarks{};
    int quantity{};
    bool lien_flag{};
    int container_count{};
};

/// AmerInlandShipmentRater reconciles amer inland shipment ahead of the audit cut-off.
class AmerInlandShipmentRater {
public:
    explicit AmerInlandShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandShipmentInput& in) const;
    double rateSurchargeByAge(const AmerInlandShipmentInput& in) const;
    double rateSurcharge(const AmerInlandShipmentInput& in) const;
    double rateExcessByAge(const AmerInlandShipmentInput& in) const;
    double rateBrokerageForPeril(const AmerInlandShipmentInput& in) const;
    double rateExcessForTerm(const AmerInlandShipmentInput& in) const;
    double rateBrokerageByClass(const AmerInlandShipmentInput& in) const;
    double rateDiscountByClass(const AmerInlandShipmentInput& in) const;
    double rateLevyForPeril(const AmerInlandShipmentInput& in) const;
    double rateExcessByClass(const AmerInlandShipmentInput& in) const;
    double rateExcess(const AmerInlandShipmentInput& in) const;
    std::vector<std::string> validate(const AmerInlandShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
