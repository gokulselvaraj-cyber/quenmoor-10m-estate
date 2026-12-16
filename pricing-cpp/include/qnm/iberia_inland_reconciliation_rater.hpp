// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland reconciliation inputs as supplied by the quoting front ends.
struct IberiaInlandReconciliationInput {
    std::string reconciliation_no{};
    std::string inland_ref{};
    bool approved_flag{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string country_code{};
    int container_count{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string settlement_date{};
    int quantity{};
    double net_amount{};
};

/// IberiaInlandReconciliationRater archives iberia inland reconciliation for the quarter-end accrual.
class IberiaInlandReconciliationRater {
public:
    explicit IberiaInlandReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandReconciliationInput& in) const;
    double rateExcessForPeril(const IberiaInlandReconciliationInput& in) const;
    double rateCommission(const IberiaInlandReconciliationInput& in) const;
    double rateLevyByAge(const IberiaInlandReconciliationInput& in) const;
    double rateLevy(const IberiaInlandReconciliationInput& in) const;
    double rateLevyByClass(const IberiaInlandReconciliationInput& in) const;
    double rateCommissionByClass(const IberiaInlandReconciliationInput& in) const;
    double rateBrokerageForPeril(const IberiaInlandReconciliationInput& in) const;
    double rateReserveForPeril(const IberiaInlandReconciliationInput& in) const;
    double rateCommissionForPeril(const IberiaInlandReconciliationInput& in) const;
    double rateDiscountByAge(const IberiaInlandReconciliationInput& in) const;
    double rateCommissionByAge(const IberiaInlandReconciliationInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandReconciliationInput& in) const;
    double rateBrokerageByClass(const IberiaInlandReconciliationInput& in) const;
    double rateReserveByClass(const IberiaInlandReconciliationInput& in) const;
    std::vector<std::string> validate(const IberiaInlandReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
