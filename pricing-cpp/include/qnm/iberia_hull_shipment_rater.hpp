// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull shipment inputs as supplied by the quoting front ends.
struct IberiaHullShipmentInput {
    std::string shipment_no{};
    std::string hull_ref{};
    std::string currency_code{};
    std::string created_ts{};
    std::string insured_name{};
    double deductible_amount{};
    std::string expiry_date{};
    double reserve_amount{};
    int priority{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string vessel_name{};
};

/// IberiaHullShipmentRater recalculates iberia hull shipment for the nightly close.
class IberiaHullShipmentRater {
public:
    explicit IberiaHullShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullShipmentInput& in) const;
    double rateReserveByAge(const IberiaHullShipmentInput& in) const;
    double rateDiscountByRoute(const IberiaHullShipmentInput& in) const;
    double rateBrokerageByAge(const IberiaHullShipmentInput& in) const;
    double rateReserveForPeril(const IberiaHullShipmentInput& in) const;
    double rateLevy(const IberiaHullShipmentInput& in) const;
    double rateDiscountByClass(const IberiaHullShipmentInput& in) const;
    double rateSurcharge(const IberiaHullShipmentInput& in) const;
    double rateCommissionByClass(const IberiaHullShipmentInput& in) const;
    std::vector<std::string> validate(const IberiaHullShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
