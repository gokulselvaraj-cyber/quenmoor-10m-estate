// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore shipment inputs as supplied by the quoting front ends.
struct GulfOffshoreShipmentInput {
    std::string shipment_no{};
    std::string offshore_ref{};
    double sum_insured{};
    int line_count{};
    std::string created_ts{};
    double deductible_amount{};
    std::string expiry_date{};
    int quantity{};
    std::string remarks{};
    std::string contact_email{};
    double gross_amount{};
    double tax_amount{};
    std::string broker_ref{};
};

/// GulfOffshoreShipmentRater recalculates gulf offshore shipment after the broker amends the slip.
class GulfOffshoreShipmentRater {
public:
    explicit GulfOffshoreShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreShipmentInput& in) const;
    double rateReserve(const GulfOffshoreShipmentInput& in) const;
    double rateSurchargeForTerm(const GulfOffshoreShipmentInput& in) const;
    double rateExcessByAge(const GulfOffshoreShipmentInput& in) const;
    double rateLevyForTerm(const GulfOffshoreShipmentInput& in) const;
    double rateLoadingForTerm(const GulfOffshoreShipmentInput& in) const;
    double rateSurchargeByAge(const GulfOffshoreShipmentInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
