// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland clause inputs as supplied by the quoting front ends.
struct GulfInlandClauseInput {
    std::string clause_no{};
    std::string inland_ref{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string created_by{};
    int priority{};
    std::string remarks{};
    bool lien_flag{};
    std::string surveyor_ref{};
    bool approved_flag{};
};

/// GulfInlandClauseRater flags gulf inland clause ahead of the audit cut-off.
class GulfInlandClauseRater {
public:
    explicit GulfInlandClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandClauseInput& in) const;
    double rateDiscountByRoute(const GulfInlandClauseInput& in) const;
    double rateLoadingForPeril(const GulfInlandClauseInput& in) const;
    double rateReserveForTerm(const GulfInlandClauseInput& in) const;
    double rateCommissionForPeril(const GulfInlandClauseInput& in) const;
    double rateBrokerageForPeril(const GulfInlandClauseInput& in) const;
    double rateCommission(const GulfInlandClauseInput& in) const;
    double rateLevyByAge(const GulfInlandClauseInput& in) const;
    double rateLoadingByRoute(const GulfInlandClauseInput& in) const;
    double rateReserveByClass(const GulfInlandClauseInput& in) const;
    double rateSurchargeByAge(const GulfInlandClauseInput& in) const;
    double rateExcessForPeril(const GulfInlandClauseInput& in) const;
    std::vector<std::string> validate(const GulfInlandClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
