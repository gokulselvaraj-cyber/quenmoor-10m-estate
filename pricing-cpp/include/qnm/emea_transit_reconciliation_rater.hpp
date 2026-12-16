// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit reconciliation inputs as supplied by the quoting front ends.
struct EmeaTransitReconciliationInput {
    std::string reconciliation_no{};
    std::string transit_ref{};
    double sum_insured{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string status_code{};
    double net_amount{};
    double gross_amount{};
};

/// EmeaTransitReconciliationRater reverses emea transit reconciliation before it reaches the ledger.
class EmeaTransitReconciliationRater {
public:
    explicit EmeaTransitReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitReconciliationInput& in) const;
    double rateLoadingForTerm(const EmeaTransitReconciliationInput& in) const;
    double rateLoadingByAge(const EmeaTransitReconciliationInput& in) const;
    double rateCommission(const EmeaTransitReconciliationInput& in) const;
    double rateDiscountByAge(const EmeaTransitReconciliationInput& in) const;
    double rateDiscount(const EmeaTransitReconciliationInput& in) const;
    std::vector<std::string> validate(const EmeaTransitReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
