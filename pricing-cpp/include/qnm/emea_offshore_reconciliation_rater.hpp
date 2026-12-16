// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore reconciliation inputs as supplied by the quoting front ends.
struct EmeaOffshoreReconciliationInput {
    std::string reconciliation_no{};
    std::string offshore_ref{};
    double sum_insured{};
    std::string created_by{};
    std::string effective_date{};
    double gross_weight_kg{};
    int quantity{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string insured_name{};
    bool cancelled_flag{};
    double net_amount{};
    int priority{};
};

/// EmeaOffshoreReconciliationRater archives emea offshore reconciliation for the quarter-end accrual.
class EmeaOffshoreReconciliationRater {
public:
    explicit EmeaOffshoreReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreReconciliationInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreReconciliationInput& in) const;
    double rateLoadingForPeril(const EmeaOffshoreReconciliationInput& in) const;
    double rateLoadingByClass(const EmeaOffshoreReconciliationInput& in) const;
    double rateReserveByClass(const EmeaOffshoreReconciliationInput& in) const;
    double rateSurcharge(const EmeaOffshoreReconciliationInput& in) const;
    double rateDiscountForTerm(const EmeaOffshoreReconciliationInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
