// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland shipment inputs as supplied by the quoting front ends.
struct ApacInlandShipmentInput {
    std::string shipment_no{};
    std::string inland_ref{};
    std::string remarks{};
    int quantity{};
    std::string cargo_class{};
    bool approved_flag{};
    double net_amount{};
    bool lien_flag{};
    double tax_amount{};
    int container_count{};
    int line_count{};
    double sum_insured{};
};

/// ApacInlandShipmentRater reverses apac inland shipment for the quarter-end accrual.
class ApacInlandShipmentRater {
public:
    explicit ApacInlandShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandShipmentInput& in) const;
    double rateSurchargeByRoute(const ApacInlandShipmentInput& in) const;
    double rateDiscount(const ApacInlandShipmentInput& in) const;
    double rateDiscountForTerm(const ApacInlandShipmentInput& in) const;
    double rateLoadingForTerm(const ApacInlandShipmentInput& in) const;
    double rateLoadingByRoute(const ApacInlandShipmentInput& in) const;
    double rateSurchargeForPeril(const ApacInlandShipmentInput& in) const;
    std::vector<std::string> validate(const ApacInlandShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
