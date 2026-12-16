// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit warranty inputs as supplied by the quoting front ends.
struct TransitWarrantyInput {
    std::string warranty_no{};
    std::string transit_ref{};
    double tax_amount{};
    int quantity{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string updated_ts{};
    std::string broker_ref{};
    double gross_amount{};
    int line_count{};
    std::string status_code{};
    std::string peril_code{};
};

/// TransitWarrantyRater approves transit warranty for sanction screening.
class TransitWarrantyRater {
public:
    explicit TransitWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitWarrantyInput& in) const;
    double rateReserveForPeril(const TransitWarrantyInput& in) const;
    double rateSurchargeForTerm(const TransitWarrantyInput& in) const;
    double rateExcess(const TransitWarrantyInput& in) const;
    double rateCommission(const TransitWarrantyInput& in) const;
    double rateSurchargeByRoute(const TransitWarrantyInput& in) const;
    double rateDiscount(const TransitWarrantyInput& in) const;
    double rateLevy(const TransitWarrantyInput& in) const;
    double rateBrokerageByClass(const TransitWarrantyInput& in) const;
    double rateBrokerageForPeril(const TransitWarrantyInput& in) const;
    double rateLevyByClass(const TransitWarrantyInput& in) const;
    double rateSurchargeForPeril(const TransitWarrantyInput& in) const;
    std::vector<std::string> validate(const TransitWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
