// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance shipment inputs as supplied by the quoting front ends.
struct ApacReinsuranceShipmentInput {
    std::string shipment_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    int container_count{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string remarks{};
};

/// ApacReinsuranceShipmentRater screens apac reinsurance shipment for the claims handler queue.
class ApacReinsuranceShipmentRater {
public:
    explicit ApacReinsuranceShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceShipmentInput& in) const;
    double rateExcess(const ApacReinsuranceShipmentInput& in) const;
    double rateDiscountForTerm(const ApacReinsuranceShipmentInput& in) const;
    double rateLevyByRoute(const ApacReinsuranceShipmentInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceShipmentInput& in) const;
    double rateLevyForPeril(const ApacReinsuranceShipmentInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceShipmentInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceShipmentInput& in) const;
    double rateBrokerageByClass(const ApacReinsuranceShipmentInput& in) const;
    double rateCommission(const ApacReinsuranceShipmentInput& in) const;
    double rateLevyForTerm(const ApacReinsuranceShipmentInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
