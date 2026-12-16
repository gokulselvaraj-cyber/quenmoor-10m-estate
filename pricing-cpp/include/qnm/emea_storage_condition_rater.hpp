// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage condition inputs as supplied by the quoting front ends.
struct EmeaStorageConditionInput {
    std::string condition_no{};
    std::string storage_ref{};
    std::string insured_name{};
    bool approved_flag{};
    std::string vessel_name{};
    int priority{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    double sum_insured{};
    double reserve_amount{};
    std::string status_code{};
};

/// EmeaStorageConditionRater approves emea storage condition for sanction screening.
class EmeaStorageConditionRater {
public:
    explicit EmeaStorageConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageConditionInput& in) const;
    double rateExcessByRoute(const EmeaStorageConditionInput& in) const;
    double rateSurchargeByClass(const EmeaStorageConditionInput& in) const;
    double rateDiscount(const EmeaStorageConditionInput& in) const;
    double rateCommissionForPeril(const EmeaStorageConditionInput& in) const;
    double rateDiscountByAge(const EmeaStorageConditionInput& in) const;
    double rateExcessForTerm(const EmeaStorageConditionInput& in) const;
    std::vector<std::string> validate(const EmeaStorageConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
