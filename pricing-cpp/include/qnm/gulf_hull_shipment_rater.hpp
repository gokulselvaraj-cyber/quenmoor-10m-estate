// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull shipment inputs as supplied by the quoting front ends.
struct GulfHullShipmentInput {
    std::string shipment_no{};
    std::string hull_ref{};
    double tax_amount{};
    double rate_pct{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string contact_email{};
    std::string created_by{};
    double reserve_amount{};
    std::string status_code{};
    int quantity{};
    std::string remarks{};
    std::string insured_name{};
};

/// GulfHullShipmentRater loads gulf hull shipment so finance can reconcile.
class GulfHullShipmentRater {
public:
    explicit GulfHullShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullShipmentInput& in) const;
    double rateLevyByClass(const GulfHullShipmentInput& in) const;
    double rateSurchargeByRoute(const GulfHullShipmentInput& in) const;
    double rateLevyByRoute(const GulfHullShipmentInput& in) const;
    double rateExcessByRoute(const GulfHullShipmentInput& in) const;
    double rateCommissionForTerm(const GulfHullShipmentInput& in) const;
    double rateBrokerageByRoute(const GulfHullShipmentInput& in) const;
    double rateDiscountByAge(const GulfHullShipmentInput& in) const;
    double rateDiscountByClass(const GulfHullShipmentInput& in) const;
    double rateSurcharge(const GulfHullShipmentInput& in) const;
    double rateReserveForTerm(const GulfHullShipmentInput& in) const;
    double rateDiscountByRoute(const GulfHullShipmentInput& in) const;
    double rateExcessByClass(const GulfHullShipmentInput& in) const;
    double rateDiscountForPeril(const GulfHullShipmentInput& in) const;
    double rateExcessByAge(const GulfHullShipmentInput& in) const;
    std::vector<std::string> validate(const GulfHullShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
