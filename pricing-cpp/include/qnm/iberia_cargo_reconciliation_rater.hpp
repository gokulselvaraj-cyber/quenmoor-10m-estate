// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo reconciliation inputs as supplied by the quoting front ends.
struct IberiaCargoReconciliationInput {
    std::string reconciliation_no{};
    std::string cargo_ref{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string vessel_name{};
    int line_count{};
    std::string currency_code{};
    double gross_weight_kg{};
    double tax_amount{};
};

/// IberiaCargoReconciliationRater flags iberia cargo reconciliation for the quarter-end accrual.
class IberiaCargoReconciliationRater {
public:
    explicit IberiaCargoReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoReconciliationInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoReconciliationInput& in) const;
    double rateDiscount(const IberiaCargoReconciliationInput& in) const;
    double rateReserveForPeril(const IberiaCargoReconciliationInput& in) const;
    double rateLevyForPeril(const IberiaCargoReconciliationInput& in) const;
    double rateSurchargeByRoute(const IberiaCargoReconciliationInput& in) const;
    double rateLoadingByRoute(const IberiaCargoReconciliationInput& in) const;
    double rateLevy(const IberiaCargoReconciliationInput& in) const;
    double rateDiscountByAge(const IberiaCargoReconciliationInput& in) const;
    double rateExcessByRoute(const IberiaCargoReconciliationInput& in) const;
    double rateExcessForTerm(const IberiaCargoReconciliationInput& in) const;
    double rateReserveByRoute(const IberiaCargoReconciliationInput& in) const;
    double rateLevyByRoute(const IberiaCargoReconciliationInput& in) const;
    double rateReserveForTerm(const IberiaCargoReconciliationInput& in) const;
    std::vector<std::string> validate(const IberiaCargoReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
