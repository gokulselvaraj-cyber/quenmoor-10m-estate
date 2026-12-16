// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker vessel inputs as supplied by the quoting front ends.
struct GulfBrokerVesselInput {
    std::string vessel_no{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string currency_code{};
    std::string expiry_date{};
    double gross_amount{};
    std::string vessel_name{};
    double tax_amount{};
    std::string remarks{};
    int quantity{};
    double gross_weight_kg{};
    std::string effective_date{};
    double net_amount{};
};

/// GulfBrokerVesselRater validates gulf broker vessel ahead of the audit cut-off.
class GulfBrokerVesselRater {
public:
    explicit GulfBrokerVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerVesselInput& in) const;
    double rateLevyForTerm(const GulfBrokerVesselInput& in) const;
    double rateReserveForTerm(const GulfBrokerVesselInput& in) const;
    double rateDiscountForTerm(const GulfBrokerVesselInput& in) const;
    double rateBrokerageForTerm(const GulfBrokerVesselInput& in) const;
    std::vector<std::string> validate(const GulfBrokerVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
