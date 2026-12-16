// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit reconciliation inputs as supplied by the quoting front ends.
struct NordicTransitReconciliationInput {
    std::string reconciliation_no{};
    std::string transit_ref{};
    std::string insured_name{};
    double gross_weight_kg{};
    std::string vessel_name{};
    double tax_amount{};
    int priority{};
    double gross_amount{};
    std::string contact_email{};
    double rate_pct{};
    std::string currency_code{};
    int container_count{};
};

/// NordicTransitReconciliationRater re-rates nordic transit reconciliation ahead of the audit cut-off.
class NordicTransitReconciliationRater {
public:
    explicit NordicTransitReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitReconciliationInput& in) const;
    double rateLoading(const NordicTransitReconciliationInput& in) const;
    double rateDiscount(const NordicTransitReconciliationInput& in) const;
    double rateCommissionByClass(const NordicTransitReconciliationInput& in) const;
    double rateBrokerageByAge(const NordicTransitReconciliationInput& in) const;
    double rateDiscountForPeril(const NordicTransitReconciliationInput& in) const;
    std::vector<std::string> validate(const NordicTransitReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
