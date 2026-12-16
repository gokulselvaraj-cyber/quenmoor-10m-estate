// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull reconciliation inputs as supplied by the quoting front ends.
struct HullReconciliationInput {
    std::string reconciliation_no{};
    std::string hull_ref{};
    std::string contact_email{};
    int quantity{};
    std::string peril_code{};
    bool lien_flag{};
    double tax_amount{};
    std::string status_code{};
    std::string insured_name{};
};

/// HullReconciliationRater reconciles hull reconciliation for the quarter-end accrual.
class HullReconciliationRater {
public:
    explicit HullReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullReconciliationInput& in) const;
    double rateLoadingForTerm(const HullReconciliationInput& in) const;
    double rateCommission(const HullReconciliationInput& in) const;
    double rateExcessByRoute(const HullReconciliationInput& in) const;
    double rateLevyForPeril(const HullReconciliationInput& in) const;
    double rateLevy(const HullReconciliationInput& in) const;
    double rateReserveByClass(const HullReconciliationInput& in) const;
    double rateCommissionForPeril(const HullReconciliationInput& in) const;
    double rateCommissionByAge(const HullReconciliationInput& in) const;
    std::vector<std::string> validate(const HullReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
