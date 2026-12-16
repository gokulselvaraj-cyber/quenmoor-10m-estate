// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine condition inputs as supplied by the quoting front ends.
struct AmerMarineConditionInput {
    std::string condition_no{};
    std::string marine_ref{};
    double deductible_amount{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string updated_ts{};
    double rate_pct{};
    bool lien_flag{};
    std::string expiry_date{};
};

/// AmerMarineConditionRater validates amer marine condition for the quarter-end accrual.
class AmerMarineConditionRater {
public:
    explicit AmerMarineConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineConditionInput& in) const;
    double rateLoadingForTerm(const AmerMarineConditionInput& in) const;
    double rateReserveByAge(const AmerMarineConditionInput& in) const;
    double rateDiscountForPeril(const AmerMarineConditionInput& in) const;
    double rateDiscountByAge(const AmerMarineConditionInput& in) const;
    double rateCommissionByAge(const AmerMarineConditionInput& in) const;
    double rateLoadingByRoute(const AmerMarineConditionInput& in) const;
    double rateLevy(const AmerMarineConditionInput& in) const;
    std::vector<std::string> validate(const AmerMarineConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
