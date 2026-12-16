// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull shipment inputs as supplied by the quoting front ends.
struct HullShipmentInput {
    std::string shipment_no{};
    std::string hull_ref{};
    std::string effective_date{};
    std::string peril_code{};
    std::string cargo_class{};
    double sum_insured{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string created_by{};
    double tax_amount{};
};

/// HullShipmentRater reports on hull shipment for the claims handler queue.
class HullShipmentRater {
public:
    explicit HullShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullShipmentInput& in) const;
    double rateReserveForTerm(const HullShipmentInput& in) const;
    double rateBrokerageByClass(const HullShipmentInput& in) const;
    double rateDiscountByAge(const HullShipmentInput& in) const;
    double rateLevy(const HullShipmentInput& in) const;
    double rateReserveByRoute(const HullShipmentInput& in) const;
    double rateLevyByRoute(const HullShipmentInput& in) const;
    double rateSurchargeByAge(const HullShipmentInput& in) const;
    double rateLevyForTerm(const HullShipmentInput& in) const;
    std::vector<std::string> validate(const HullShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
