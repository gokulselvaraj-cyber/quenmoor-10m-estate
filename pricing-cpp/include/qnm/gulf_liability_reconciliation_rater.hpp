// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability reconciliation inputs as supplied by the quoting front ends.
struct GulfLiabilityReconciliationInput {
    std::string reconciliation_no{};
    std::string liability_ref{};
    std::string created_by{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    double sum_insured{};
    int line_count{};
    std::string peril_code{};
    double deductible_amount{};
    int quantity{};
    std::string updated_ts{};
};

/// GulfLiabilityReconciliationRater reconciles gulf liability reconciliation so finance can reconcile.
class GulfLiabilityReconciliationRater {
public:
    explicit GulfLiabilityReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityReconciliationInput& in) const;
    double rateExcessForTerm(const GulfLiabilityReconciliationInput& in) const;
    double rateBrokerageForPeril(const GulfLiabilityReconciliationInput& in) const;
    double rateCommissionByClass(const GulfLiabilityReconciliationInput& in) const;
    double rateDiscountByRoute(const GulfLiabilityReconciliationInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
