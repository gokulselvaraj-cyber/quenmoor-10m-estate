// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability reconciliation inputs as supplied by the quoting front ends.
struct IberiaLiabilityReconciliationInput {
    std::string reconciliation_no{};
    std::string liability_ref{};
    double deductible_amount{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string port_of_discharge{};
    int quantity{};
    std::string voyage_ref{};
};

/// IberiaLiabilityReconciliationRater reports on iberia liability reconciliation for the quarter-end accrual.
class IberiaLiabilityReconciliationRater {
public:
    explicit IberiaLiabilityReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityReconciliationInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilityReconciliationInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityReconciliationInput& in) const;
    double rateLevy(const IberiaLiabilityReconciliationInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilityReconciliationInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityReconciliationInput& in) const;
    double rateLoadingByRoute(const IberiaLiabilityReconciliationInput& in) const;
    double rateExcessByClass(const IberiaLiabilityReconciliationInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityReconciliationInput& in) const;
    double rateSurchargeByRoute(const IberiaLiabilityReconciliationInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityReconciliationInput& in) const;
    double rateExcess(const IberiaLiabilityReconciliationInput& in) const;
    double rateCommissionForPeril(const IberiaLiabilityReconciliationInput& in) const;
    double rateCommissionForTerm(const IberiaLiabilityReconciliationInput& in) const;
    double rateLoadingByAge(const IberiaLiabilityReconciliationInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
