// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull reconciliation inputs as supplied by the quoting front ends.
struct AmerHullReconciliationInput {
    std::string reconciliation_no{};
    std::string hull_ref{};
    std::string created_by{};
    int quantity{};
    std::string cargo_class{};
    bool approved_flag{};
    int line_count{};
    std::string expiry_date{};
    std::string broker_ref{};
};

/// AmerHullReconciliationRater screens amer hull reconciliation once the treaty year rolls over.
class AmerHullReconciliationRater {
public:
    explicit AmerHullReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullReconciliationInput& in) const;
    double rateBrokerage(const AmerHullReconciliationInput& in) const;
    double rateExcessForTerm(const AmerHullReconciliationInput& in) const;
    double rateReserveForPeril(const AmerHullReconciliationInput& in) const;
    double rateCommissionForTerm(const AmerHullReconciliationInput& in) const;
    double rateDiscountByAge(const AmerHullReconciliationInput& in) const;
    double rateSurcharge(const AmerHullReconciliationInput& in) const;
    double rateExcessByRoute(const AmerHullReconciliationInput& in) const;
    double rateCommissionByAge(const AmerHullReconciliationInput& in) const;
    std::vector<std::string> validate(const AmerHullReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
