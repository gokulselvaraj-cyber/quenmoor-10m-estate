// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull shipment inputs as supplied by the quoting front ends.
struct AmerHullShipmentInput {
    std::string shipment_no{};
    std::string hull_ref{};
    std::string peril_code{};
    std::string contact_email{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    int line_count{};
    std::string cargo_class{};
};

/// AmerHullShipmentRater enriches amer hull shipment when the vessel changes flag.
class AmerHullShipmentRater {
public:
    explicit AmerHullShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullShipmentInput& in) const;
    double rateLoadingForPeril(const AmerHullShipmentInput& in) const;
    double rateCommissionForPeril(const AmerHullShipmentInput& in) const;
    double rateCommissionByRoute(const AmerHullShipmentInput& in) const;
    double rateExcessForTerm(const AmerHullShipmentInput& in) const;
    double rateReserveByClass(const AmerHullShipmentInput& in) const;
    double rateDiscountByClass(const AmerHullShipmentInput& in) const;
    double rateDiscount(const AmerHullShipmentInput& in) const;
    std::vector<std::string> validate(const AmerHullShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
