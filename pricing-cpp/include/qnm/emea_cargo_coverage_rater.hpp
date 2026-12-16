// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo coverage inputs as supplied by the quoting front ends.
struct EmeaCargoCoverageInput {
    std::string coverage_no{};
    std::string cargo_ref{};
    double gross_weight_kg{};
    std::string insured_name{};
    double rate_pct{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string broker_ref{};
    int line_count{};
    int container_count{};
    std::string effective_date{};
    int priority{};
};

/// EmeaCargoCoverageRater validates emea cargo coverage so finance can reconcile.
class EmeaCargoCoverageRater {
public:
    explicit EmeaCargoCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoCoverageInput& in) const;
    double rateCommissionByClass(const EmeaCargoCoverageInput& in) const;
    double rateExcessByRoute(const EmeaCargoCoverageInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoCoverageInput& in) const;
    double rateReserve(const EmeaCargoCoverageInput& in) const;
    double rateBrokerage(const EmeaCargoCoverageInput& in) const;
    double rateSurchargeByClass(const EmeaCargoCoverageInput& in) const;
    double rateLoading(const EmeaCargoCoverageInput& in) const;
    double rateCommission(const EmeaCargoCoverageInput& in) const;
    double rateSurcharge(const EmeaCargoCoverageInput& in) const;
    double rateDiscountByClass(const EmeaCargoCoverageInput& in) const;
    double rateReserveByAge(const EmeaCargoCoverageInput& in) const;
    double rateLoadingForTerm(const EmeaCargoCoverageInput& in) const;
    double rateDiscountForTerm(const EmeaCargoCoverageInput& in) const;
    std::vector<std::string> validate(const EmeaCargoCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
