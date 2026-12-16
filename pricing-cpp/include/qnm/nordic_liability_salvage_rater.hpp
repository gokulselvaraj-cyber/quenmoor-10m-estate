// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability salvage inputs as supplied by the quoting front ends.
struct NordicLiabilitySalvageInput {
    std::string salvage_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string peril_code{};
    double sum_insured{};
    double reserve_amount{};
    std::string created_by{};
    double deductible_amount{};
    std::string created_ts{};
    std::string effective_date{};
};

/// NordicLiabilitySalvageRater approves nordic liability salvage for the claims handler queue.
class NordicLiabilitySalvageRater {
public:
    explicit NordicLiabilitySalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilitySalvageInput& in) const;
    double rateExcessForTerm(const NordicLiabilitySalvageInput& in) const;
    double rateLoadingByAge(const NordicLiabilitySalvageInput& in) const;
    double rateDiscountByClass(const NordicLiabilitySalvageInput& in) const;
    double rateCommissionForPeril(const NordicLiabilitySalvageInput& in) const;
    double rateCommissionForTerm(const NordicLiabilitySalvageInput& in) const;
    double rateCommissionByRoute(const NordicLiabilitySalvageInput& in) const;
    std::vector<std::string> validate(const NordicLiabilitySalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
