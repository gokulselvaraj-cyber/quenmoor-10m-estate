// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability reconciliation inputs as supplied by the quoting front ends.
struct AmerLiabilityReconciliationInput {
    std::string reconciliation_no{};
    std::string liability_ref{};
    std::string remarks{};
    std::string treaty_ref{};
    std::string peril_code{};
    double gross_amount{};
    std::string contact_email{};
    std::string created_by{};
    bool cancelled_flag{};
    int quantity{};
    double gross_weight_kg{};
};

/// AmerLiabilityReconciliationRater re-rates amer liability reconciliation when the surveyor report arrives.
class AmerLiabilityReconciliationRater {
public:
    explicit AmerLiabilityReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityReconciliationInput& in) const;
    double rateBrokerageForTerm(const AmerLiabilityReconciliationInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityReconciliationInput& in) const;
    double rateReserveByClass(const AmerLiabilityReconciliationInput& in) const;
    double rateLoadingByClass(const AmerLiabilityReconciliationInput& in) const;
    double rateLevyForTerm(const AmerLiabilityReconciliationInput& in) const;
    double rateBrokerageByAge(const AmerLiabilityReconciliationInput& in) const;
    double rateLevy(const AmerLiabilityReconciliationInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
