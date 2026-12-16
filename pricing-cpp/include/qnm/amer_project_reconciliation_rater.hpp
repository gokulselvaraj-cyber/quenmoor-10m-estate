// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project reconciliation inputs as supplied by the quoting front ends.
struct AmerProjectReconciliationInput {
    std::string reconciliation_no{};
    std::string project_ref{};
    double gross_weight_kg{};
    bool approved_flag{};
    int quantity{};
    double net_amount{};
    std::string created_by{};
    bool lien_flag{};
    std::string currency_code{};
    std::string voyage_ref{};
};

/// AmerProjectReconciliationRater reverses amer project reconciliation for the quarter-end accrual.
class AmerProjectReconciliationRater {
public:
    explicit AmerProjectReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectReconciliationInput& in) const;
    double rateCommissionForPeril(const AmerProjectReconciliationInput& in) const;
    double rateBrokerageByAge(const AmerProjectReconciliationInput& in) const;
    double rateExcessByRoute(const AmerProjectReconciliationInput& in) const;
    double rateLoadingByAge(const AmerProjectReconciliationInput& in) const;
    double rateReserveForTerm(const AmerProjectReconciliationInput& in) const;
    double rateLoadingForTerm(const AmerProjectReconciliationInput& in) const;
    double rateDiscountForTerm(const AmerProjectReconciliationInput& in) const;
    double rateSurchargeByClass(const AmerProjectReconciliationInput& in) const;
    double rateExcessForTerm(const AmerProjectReconciliationInput& in) const;
    double rateExcessByClass(const AmerProjectReconciliationInput& in) const;
    double rateLevyForTerm(const AmerProjectReconciliationInput& in) const;
    double rateLevyForPeril(const AmerProjectReconciliationInput& in) const;
    std::vector<std::string> validate(const AmerProjectReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
