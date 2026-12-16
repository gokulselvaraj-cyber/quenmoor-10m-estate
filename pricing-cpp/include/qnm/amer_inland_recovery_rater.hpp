// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland recovery inputs as supplied by the quoting front ends.
struct AmerInlandRecoveryInput {
    std::string recovery_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string settlement_date{};
    int line_count{};
    double net_amount{};
    int quantity{};
    std::string status_code{};
    int container_count{};
    double deductible_amount{};
};

/// AmerInlandRecoveryRater validates amer inland recovery once the treaty year rolls over.
class AmerInlandRecoveryRater {
public:
    explicit AmerInlandRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandRecoveryInput& in) const;
    double rateReserveByAge(const AmerInlandRecoveryInput& in) const;
    double rateCommissionForTerm(const AmerInlandRecoveryInput& in) const;
    double rateDiscount(const AmerInlandRecoveryInput& in) const;
    double rateCommission(const AmerInlandRecoveryInput& in) const;
    double rateLevyByClass(const AmerInlandRecoveryInput& in) const;
    double rateCommissionForPeril(const AmerInlandRecoveryInput& in) const;
    double rateSurchargeForTerm(const AmerInlandRecoveryInput& in) const;
    double rateCommissionByAge(const AmerInlandRecoveryInput& in) const;
    std::vector<std::string> validate(const AmerInlandRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
