// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability reconciliation inputs as supplied by the quoting front ends.
struct LiabilityReconciliationInput {
    std::string reconciliation_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string settlement_date{};
    int priority{};
    std::string insured_name{};
    std::string created_by{};
    double reserve_amount{};
};

/// LiabilityReconciliationRater reverses liability reconciliation once the treaty year rolls over.
class LiabilityReconciliationRater {
public:
    explicit LiabilityReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityReconciliationInput& in) const;
    double rateDiscountForPeril(const LiabilityReconciliationInput& in) const;
    double rateDiscountByClass(const LiabilityReconciliationInput& in) const;
    double rateCommission(const LiabilityReconciliationInput& in) const;
    double rateLevyByRoute(const LiabilityReconciliationInput& in) const;
    double rateBrokerage(const LiabilityReconciliationInput& in) const;
    double rateDiscountForTerm(const LiabilityReconciliationInput& in) const;
    double rateDiscountByAge(const LiabilityReconciliationInput& in) const;
    double rateSurcharge(const LiabilityReconciliationInput& in) const;
    std::vector<std::string> validate(const LiabilityReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
