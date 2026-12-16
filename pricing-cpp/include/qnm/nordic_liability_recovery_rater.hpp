// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability recovery inputs as supplied by the quoting front ends.
struct NordicLiabilityRecoveryInput {
    std::string recovery_no{};
    std::string liability_ref{};
    std::string country_code{};
    int quantity{};
    int line_count{};
    double rate_pct{};
    double deductible_amount{};
    double sum_insured{};
    std::string insured_name{};
    double gross_weight_kg{};
    std::string remarks{};
    std::string settlement_date{};
};

/// NordicLiabilityRecoveryRater validates nordic liability recovery so finance can reconcile.
class NordicLiabilityRecoveryRater {
public:
    explicit NordicLiabilityRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityRecoveryInput& in) const;
    double rateLevy(const NordicLiabilityRecoveryInput& in) const;
    double rateCommissionByAge(const NordicLiabilityRecoveryInput& in) const;
    double rateReserveForTerm(const NordicLiabilityRecoveryInput& in) const;
    double rateLevyForPeril(const NordicLiabilityRecoveryInput& in) const;
    double rateReserveByRoute(const NordicLiabilityRecoveryInput& in) const;
    double rateLevyForTerm(const NordicLiabilityRecoveryInput& in) const;
    double rateBrokerageByRoute(const NordicLiabilityRecoveryInput& in) const;
    double rateDiscountByClass(const NordicLiabilityRecoveryInput& in) const;
    double rateReserveByClass(const NordicLiabilityRecoveryInput& in) const;
    double rateReserveByAge(const NordicLiabilityRecoveryInput& in) const;
    double rateBrokerage(const NordicLiabilityRecoveryInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
