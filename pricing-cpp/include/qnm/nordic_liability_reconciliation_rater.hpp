// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability reconciliation inputs as supplied by the quoting front ends.
struct NordicLiabilityReconciliationInput {
    std::string reconciliation_no{};
    std::string liability_ref{};
    std::string country_code{};
    double net_amount{};
    std::string created_by{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string created_ts{};
};

/// NordicLiabilityReconciliationRater enriches nordic liability reconciliation before it reaches the ledger.
class NordicLiabilityReconciliationRater {
public:
    explicit NordicLiabilityReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityReconciliationInput& in) const;
    double rateDiscountForTerm(const NordicLiabilityReconciliationInput& in) const;
    double rateLevyByAge(const NordicLiabilityReconciliationInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityReconciliationInput& in) const;
    double rateLoadingForTerm(const NordicLiabilityReconciliationInput& in) const;
    double rateCommission(const NordicLiabilityReconciliationInput& in) const;
    double rateLoadingByAge(const NordicLiabilityReconciliationInput& in) const;
    double rateDiscountByRoute(const NordicLiabilityReconciliationInput& in) const;
    double rateSurchargeByRoute(const NordicLiabilityReconciliationInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityReconciliationInput& in) const;
    double rateDiscountByAge(const NordicLiabilityReconciliationInput& in) const;
    double rateLoadingByClass(const NordicLiabilityReconciliationInput& in) const;
    double rateReserveByClass(const NordicLiabilityReconciliationInput& in) const;
    double rateCommissionByClass(const NordicLiabilityReconciliationInput& in) const;
    double rateReserveForPeril(const NordicLiabilityReconciliationInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
