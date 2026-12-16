// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo reconciliation inputs as supplied by the quoting front ends.
struct GulfCargoReconciliationInput {
    std::string reconciliation_no{};
    std::string cargo_ref{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string contact_email{};
    std::string currency_code{};
    std::string broker_ref{};
    int quantity{};
    double rate_pct{};
    int line_count{};
    std::string status_code{};
    std::string expiry_date{};
};

/// GulfCargoReconciliationRater enriches gulf cargo reconciliation after the broker amends the slip.
class GulfCargoReconciliationRater {
public:
    explicit GulfCargoReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoReconciliationInput& in) const;
    double rateExcessByAge(const GulfCargoReconciliationInput& in) const;
    double rateLevyByClass(const GulfCargoReconciliationInput& in) const;
    double rateBrokerageByClass(const GulfCargoReconciliationInput& in) const;
    double rateSurchargeByClass(const GulfCargoReconciliationInput& in) const;
    double rateCommissionByAge(const GulfCargoReconciliationInput& in) const;
    double rateDiscountForTerm(const GulfCargoReconciliationInput& in) const;
    double rateDiscountByClass(const GulfCargoReconciliationInput& in) const;
    double rateExcessForTerm(const GulfCargoReconciliationInput& in) const;
    double rateLevyForPeril(const GulfCargoReconciliationInput& in) const;
    double rateCommissionForPeril(const GulfCargoReconciliationInput& in) const;
    double rateLevy(const GulfCargoReconciliationInput& in) const;
    double rateExcessForPeril(const GulfCargoReconciliationInput& in) const;
    double rateLoading(const GulfCargoReconciliationInput& in) const;
    std::vector<std::string> validate(const GulfCargoReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
