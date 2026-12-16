// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker shipment inputs as supplied by the quoting front ends.
struct EmeaBrokerShipmentInput {
    std::string shipment_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string insured_name{};
    int line_count{};
    std::string cargo_class{};
    double tax_amount{};
    std::string country_code{};
    int priority{};
    bool lien_flag{};
    double net_amount{};
    std::string peril_code{};
    std::string surveyor_ref{};
};

/// EmeaBrokerShipmentRater approves emea broker shipment when the surveyor report arrives.
class EmeaBrokerShipmentRater {
public:
    explicit EmeaBrokerShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerShipmentInput& in) const;
    double rateCommissionForTerm(const EmeaBrokerShipmentInput& in) const;
    double rateSurchargeByClass(const EmeaBrokerShipmentInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerShipmentInput& in) const;
    double rateDiscountForPeril(const EmeaBrokerShipmentInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerShipmentInput& in) const;
    double rateLevyByClass(const EmeaBrokerShipmentInput& in) const;
    double rateCommissionByClass(const EmeaBrokerShipmentInput& in) const;
    double rateBrokerage(const EmeaBrokerShipmentInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
