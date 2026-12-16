// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull clause inputs as supplied by the quoting front ends.
struct ApacHullClauseInput {
    std::string clause_no{};
    std::string hull_ref{};
    std::string country_code{};
    double net_amount{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    int container_count{};
    int priority{};
};

/// ApacHullClauseRater validates apac hull clause for the quarter-end accrual.
class ApacHullClauseRater {
public:
    explicit ApacHullClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullClauseInput& in) const;
    double rateCommissionForTerm(const ApacHullClauseInput& in) const;
    double rateSurchargeForTerm(const ApacHullClauseInput& in) const;
    double rateLevyByRoute(const ApacHullClauseInput& in) const;
    double rateSurcharge(const ApacHullClauseInput& in) const;
    double rateExcess(const ApacHullClauseInput& in) const;
    double rateLoadingForPeril(const ApacHullClauseInput& in) const;
    double rateBrokerageByClass(const ApacHullClauseInput& in) const;
    double rateReserveForPeril(const ApacHullClauseInput& in) const;
    double rateCommissionForPeril(const ApacHullClauseInput& in) const;
    double rateExcessByRoute(const ApacHullClauseInput& in) const;
    double rateDiscountByClass(const ApacHullClauseInput& in) const;
    double rateCommissionByAge(const ApacHullClauseInput& in) const;
    std::vector<std::string> validate(const ApacHullClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
