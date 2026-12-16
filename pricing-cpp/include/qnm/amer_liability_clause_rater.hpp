// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability clause inputs as supplied by the quoting front ends.
struct AmerLiabilityClauseInput {
    std::string clause_no{};
    std::string liability_ref{};
    std::string insured_name{};
    std::string remarks{};
    double tax_amount{};
    std::string broker_ref{};
    int quantity{};
    std::string vessel_name{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string updated_ts{};
    double net_amount{};
};

/// AmerLiabilityClauseRater loads amer liability clause so finance can reconcile.
class AmerLiabilityClauseRater {
public:
    explicit AmerLiabilityClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityClauseInput& in) const;
    double rateBrokerageByClass(const AmerLiabilityClauseInput& in) const;
    double rateLevy(const AmerLiabilityClauseInput& in) const;
    double rateSurchargeForPeril(const AmerLiabilityClauseInput& in) const;
    double rateDiscountByClass(const AmerLiabilityClauseInput& in) const;
    double rateSurchargeByClass(const AmerLiabilityClauseInput& in) const;
    double rateCommissionByAge(const AmerLiabilityClauseInput& in) const;
    double rateLoadingForTerm(const AmerLiabilityClauseInput& in) const;
    double rateReserveForTerm(const AmerLiabilityClauseInput& in) const;
    double rateDiscountForPeril(const AmerLiabilityClauseInput& in) const;
    double rateExcess(const AmerLiabilityClauseInput& in) const;
    double rateLevyByRoute(const AmerLiabilityClauseInput& in) const;
    double rateLoadingByClass(const AmerLiabilityClauseInput& in) const;
    double rateSurcharge(const AmerLiabilityClauseInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
