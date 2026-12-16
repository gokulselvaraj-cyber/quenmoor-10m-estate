// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance clause inputs as supplied by the quoting front ends.
struct ReinsuranceClauseInput {
    std::string clause_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    std::string remarks{};
    std::string broker_ref{};
    double reserve_amount{};
    int priority{};
    std::string port_of_discharge{};
    double tax_amount{};
    double rate_pct{};
};

/// ReinsuranceClauseRater enriches reinsurance clause so finance can reconcile.
class ReinsuranceClauseRater {
public:
    explicit ReinsuranceClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceClauseInput& in) const;
    double rateExcess(const ReinsuranceClauseInput& in) const;
    double rateBrokerage(const ReinsuranceClauseInput& in) const;
    double rateSurchargeForPeril(const ReinsuranceClauseInput& in) const;
    double rateLoadingByClass(const ReinsuranceClauseInput& in) const;
    double rateSurchargeForTerm(const ReinsuranceClauseInput& in) const;
    double rateSurchargeByClass(const ReinsuranceClauseInput& in) const;
    double rateSurchargeByAge(const ReinsuranceClauseInput& in) const;
    double rateExcessByClass(const ReinsuranceClauseInput& in) const;
    double rateDiscountByRoute(const ReinsuranceClauseInput& in) const;
    double rateCommissionByAge(const ReinsuranceClauseInput& in) const;
    double rateDiscountByClass(const ReinsuranceClauseInput& in) const;
    double rateReserveByAge(const ReinsuranceClauseInput& in) const;
    std::vector<std::string> validate(const ReinsuranceClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
