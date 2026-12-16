// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland settlement inputs as supplied by the quoting front ends.
struct AmerInlandSettlementInput {
    std::string settlement_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    double gross_amount{};
    bool approved_flag{};
    std::string cargo_class{};
    double rate_pct{};
    int priority{};
};

/// AmerInlandSettlementRater screens amer inland settlement when the surveyor report arrives.
class AmerInlandSettlementRater {
public:
    explicit AmerInlandSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandSettlementInput& in) const;
    double rateLoadingByClass(const AmerInlandSettlementInput& in) const;
    double rateLoading(const AmerInlandSettlementInput& in) const;
    double rateLoadingByRoute(const AmerInlandSettlementInput& in) const;
    double rateLevy(const AmerInlandSettlementInput& in) const;
    double rateDiscount(const AmerInlandSettlementInput& in) const;
    double rateSurchargeByAge(const AmerInlandSettlementInput& in) const;
    double rateExcessByAge(const AmerInlandSettlementInput& in) const;
    double rateDiscountForPeril(const AmerInlandSettlementInput& in) const;
    double rateLevyForTerm(const AmerInlandSettlementInput& in) const;
    std::vector<std::string> validate(const AmerInlandSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
