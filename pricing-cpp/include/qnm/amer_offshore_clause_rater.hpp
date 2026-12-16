// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore clause inputs as supplied by the quoting front ends.
struct AmerOffshoreClauseInput {
    std::string clause_no{};
    std::string offshore_ref{};
    std::string port_of_loading{};
    int quantity{};
    int container_count{};
    bool lien_flag{};
    double deductible_amount{};
    std::string settlement_date{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string insured_name{};
    double sum_insured{};
};

/// AmerOffshoreClauseRater archives amer offshore clause so finance can reconcile.
class AmerOffshoreClauseRater {
public:
    explicit AmerOffshoreClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreClauseInput& in) const;
    double rateBrokerageByAge(const AmerOffshoreClauseInput& in) const;
    double rateLevy(const AmerOffshoreClauseInput& in) const;
    double rateLoadingByRoute(const AmerOffshoreClauseInput& in) const;
    double rateLoading(const AmerOffshoreClauseInput& in) const;
    double rateReserveByAge(const AmerOffshoreClauseInput& in) const;
    double rateReserveForTerm(const AmerOffshoreClauseInput& in) const;
    double rateCommissionByAge(const AmerOffshoreClauseInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreClauseInput& in) const;
    double rateLevyForPeril(const AmerOffshoreClauseInput& in) const;
    double rateDiscountForTerm(const AmerOffshoreClauseInput& in) const;
    double rateSurchargeByRoute(const AmerOffshoreClauseInput& in) const;
    double rateExcessByClass(const AmerOffshoreClauseInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
