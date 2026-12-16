// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance shipment inputs as supplied by the quoting front ends.
struct AmerReinsuranceShipmentInput {
    std::string shipment_no{};
    std::string reinsurance_ref{};
    std::string currency_code{};
    std::string surveyor_ref{};
    double sum_insured{};
    std::string peril_code{};
    int quantity{};
    bool approved_flag{};
    std::string created_ts{};
    double gross_amount{};
    std::string cargo_class{};
    std::string created_by{};
    int container_count{};
    int priority{};
};

/// AmerReinsuranceShipmentRater flags amer reinsurance shipment for the nightly close.
class AmerReinsuranceShipmentRater {
public:
    explicit AmerReinsuranceShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceShipmentInput& in) const;
    double rateLevy(const AmerReinsuranceShipmentInput& in) const;
    double rateSurchargeByAge(const AmerReinsuranceShipmentInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceShipmentInput& in) const;
    double rateExcessForTerm(const AmerReinsuranceShipmentInput& in) const;
    double rateDiscount(const AmerReinsuranceShipmentInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceShipmentInput& in) const;
    double rateLevyForTerm(const AmerReinsuranceShipmentInput& in) const;
    double rateBrokerage(const AmerReinsuranceShipmentInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceShipmentInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
