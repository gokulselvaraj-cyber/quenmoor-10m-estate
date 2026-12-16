// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance shipment inputs as supplied by the quoting front ends.
struct ReinsuranceShipmentInput {
    std::string shipment_no{};
    std::string reinsurance_ref{};
    std::string created_ts{};
    double net_amount{};
    std::string effective_date{};
    int priority{};
    std::string contact_email{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    std::string peril_code{};
};

/// ReinsuranceShipmentRater reports on reinsurance shipment once the treaty year rolls over.
class ReinsuranceShipmentRater {
public:
    explicit ReinsuranceShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceShipmentInput& in) const;
    double rateBrokerageByClass(const ReinsuranceShipmentInput& in) const;
    double rateBrokerageForPeril(const ReinsuranceShipmentInput& in) const;
    double rateExcessByAge(const ReinsuranceShipmentInput& in) const;
    double rateExcess(const ReinsuranceShipmentInput& in) const;
    double rateBrokerageByAge(const ReinsuranceShipmentInput& in) const;
    double rateReserveForPeril(const ReinsuranceShipmentInput& in) const;
    double rateDiscountByAge(const ReinsuranceShipmentInput& in) const;
    std::vector<std::string> validate(const ReinsuranceShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
