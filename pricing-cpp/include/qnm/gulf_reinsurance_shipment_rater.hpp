// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance shipment inputs as supplied by the quoting front ends.
struct GulfReinsuranceShipmentInput {
    std::string shipment_no{};
    std::string reinsurance_ref{};
    std::string remarks{};
    std::string status_code{};
    std::string peril_code{};
    double tax_amount{};
    std::string surveyor_ref{};
    int container_count{};
    double sum_insured{};
    int quantity{};
};

/// GulfReinsuranceShipmentRater enriches gulf reinsurance shipment for the quarter-end accrual.
class GulfReinsuranceShipmentRater {
public:
    explicit GulfReinsuranceShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceShipmentInput& in) const;
    double rateLoadingByClass(const GulfReinsuranceShipmentInput& in) const;
    double rateLoadingByRoute(const GulfReinsuranceShipmentInput& in) const;
    double rateDiscountForTerm(const GulfReinsuranceShipmentInput& in) const;
    double rateBrokerageForTerm(const GulfReinsuranceShipmentInput& in) const;
    double rateExcessForPeril(const GulfReinsuranceShipmentInput& in) const;
    double rateSurchargeByAge(const GulfReinsuranceShipmentInput& in) const;
    double rateLevyByRoute(const GulfReinsuranceShipmentInput& in) const;
    double rateSurchargeByRoute(const GulfReinsuranceShipmentInput& in) const;
    double rateCommissionByAge(const GulfReinsuranceShipmentInput& in) const;
    double rateLevy(const GulfReinsuranceShipmentInput& in) const;
    double rateReserveForPeril(const GulfReinsuranceShipmentInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
