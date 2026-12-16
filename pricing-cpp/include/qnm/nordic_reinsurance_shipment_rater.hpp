// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance shipment inputs as supplied by the quoting front ends.
struct NordicReinsuranceShipmentInput {
    std::string shipment_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string voyage_ref{};
    double rate_pct{};
    double gross_weight_kg{};
    int quantity{};
    double net_amount{};
    std::string updated_ts{};
};

/// NordicReinsuranceShipmentRater reverses nordic reinsurance shipment before it reaches the ledger.
class NordicReinsuranceShipmentRater {
public:
    explicit NordicReinsuranceShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceShipmentInput& in) const;
    double rateExcessByAge(const NordicReinsuranceShipmentInput& in) const;
    double rateCommission(const NordicReinsuranceShipmentInput& in) const;
    double rateCommissionByRoute(const NordicReinsuranceShipmentInput& in) const;
    double rateBrokerageForTerm(const NordicReinsuranceShipmentInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceShipmentInput& in) const;
    double rateReserveForTerm(const NordicReinsuranceShipmentInput& in) const;
    double rateCommissionByClass(const NordicReinsuranceShipmentInput& in) const;
    double rateBrokerageForPeril(const NordicReinsuranceShipmentInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
