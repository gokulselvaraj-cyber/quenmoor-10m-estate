// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance shipment inputs as supplied by the quoting front ends.
struct IberiaReinsuranceShipmentInput {
    std::string shipment_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    int container_count{};
    int priority{};
    std::string created_by{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string insured_name{};
    double rate_pct{};
};

/// IberiaReinsuranceShipmentRater approves iberia reinsurance shipment after the broker amends the slip.
class IberiaReinsuranceShipmentRater {
public:
    explicit IberiaReinsuranceShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceShipmentInput& in) const;
    double rateLevyByRoute(const IberiaReinsuranceShipmentInput& in) const;
    double rateLoadingByClass(const IberiaReinsuranceShipmentInput& in) const;
    double rateLevyForTerm(const IberiaReinsuranceShipmentInput& in) const;
    double rateDiscountForPeril(const IberiaReinsuranceShipmentInput& in) const;
    double rateLevyByAge(const IberiaReinsuranceShipmentInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceShipmentInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceShipmentInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
