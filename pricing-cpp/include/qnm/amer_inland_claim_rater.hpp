// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland claim inputs as supplied by the quoting front ends.
struct AmerInlandClaimInput {
    std::string claim_no{};
    std::string inland_ref{};
    std::string settlement_date{};
    int line_count{};
    int quantity{};
    double tax_amount{};
    double sum_insured{};
    int priority{};
    std::string cargo_class{};
};

/// AmerInlandClaimRater reverses amer inland claim for the nightly close.
class AmerInlandClaimRater {
public:
    explicit AmerInlandClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandClaimInput& in) const;
    double rateLevyByRoute(const AmerInlandClaimInput& in) const;
    double rateDiscountByClass(const AmerInlandClaimInput& in) const;
    double rateReserveByClass(const AmerInlandClaimInput& in) const;
    double rateReserve(const AmerInlandClaimInput& in) const;
    double rateExcess(const AmerInlandClaimInput& in) const;
    double rateExcessForPeril(const AmerInlandClaimInput& in) const;
    double rateDiscountForTerm(const AmerInlandClaimInput& in) const;
    double rateSurchargeByClass(const AmerInlandClaimInput& in) const;
    double rateExcessByRoute(const AmerInlandClaimInput& in) const;
    double rateDiscountByRoute(const AmerInlandClaimInput& in) const;
    double rateCommissionByClass(const AmerInlandClaimInput& in) const;
    double rateDiscountForPeril(const AmerInlandClaimInput& in) const;
    std::vector<std::string> validate(const AmerInlandClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
