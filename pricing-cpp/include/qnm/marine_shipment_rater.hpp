// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine shipment inputs as supplied by the quoting front ends.
struct MarineShipmentInput {
    std::string shipment_no{};
    std::string marine_ref{};
    int priority{};
    double sum_insured{};
    double gross_amount{};
    std::string broker_ref{};
    bool approved_flag{};
    int line_count{};
    std::string created_ts{};
    std::string peril_code{};
    std::string remarks{};
    std::string country_code{};
    double gross_weight_kg{};
};

/// MarineShipmentRater recalculates marine shipment for sanction screening.
class MarineShipmentRater {
public:
    explicit MarineShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineShipmentInput& in) const;
    double rateSurchargeByAge(const MarineShipmentInput& in) const;
    double rateCommission(const MarineShipmentInput& in) const;
    double rateLevyByClass(const MarineShipmentInput& in) const;
    double rateReserveForTerm(const MarineShipmentInput& in) const;
    double rateExcessForTerm(const MarineShipmentInput& in) const;
    double rateExcessByAge(const MarineShipmentInput& in) const;
    double rateSurchargeByClass(const MarineShipmentInput& in) const;
    std::vector<std::string> validate(const MarineShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
