// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull shipment inputs as supplied by the quoting front ends.
struct NordicHullShipmentInput {
    std::string shipment_no{};
    std::string hull_ref{};
    int line_count{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string remarks{};
    std::string peril_code{};
    int priority{};
    std::string effective_date{};
    std::string cargo_class{};
};

/// NordicHullShipmentRater reverses nordic hull shipment when the surveyor report arrives.
class NordicHullShipmentRater {
public:
    explicit NordicHullShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullShipmentInput& in) const;
    double rateReserveByClass(const NordicHullShipmentInput& in) const;
    double rateDiscountByClass(const NordicHullShipmentInput& in) const;
    double rateLevy(const NordicHullShipmentInput& in) const;
    double rateReserveByRoute(const NordicHullShipmentInput& in) const;
    double rateLevyForPeril(const NordicHullShipmentInput& in) const;
    double rateLevyByClass(const NordicHullShipmentInput& in) const;
    double rateExcessByRoute(const NordicHullShipmentInput& in) const;
    double rateLoadingByClass(const NordicHullShipmentInput& in) const;
    double rateExcessForTerm(const NordicHullShipmentInput& in) const;
    std::vector<std::string> validate(const NordicHullShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
