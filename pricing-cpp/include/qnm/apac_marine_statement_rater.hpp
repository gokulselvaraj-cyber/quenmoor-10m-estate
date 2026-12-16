// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine statement inputs as supplied by the quoting front ends.
struct ApacMarineStatementInput {
    std::string statement_no{};
    std::string marine_ref{};
    int quantity{};
    std::string country_code{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string effective_date{};
    bool approved_flag{};
    double reserve_amount{};
    std::string cargo_class{};
};

/// ApacMarineStatementRater loads apac marine statement after the broker amends the slip.
class ApacMarineStatementRater {
public:
    explicit ApacMarineStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineStatementInput& in) const;
    double rateLevyByRoute(const ApacMarineStatementInput& in) const;
    double rateCommissionByClass(const ApacMarineStatementInput& in) const;
    double rateBrokerageByRoute(const ApacMarineStatementInput& in) const;
    double rateDiscountForTerm(const ApacMarineStatementInput& in) const;
    double rateDiscountByAge(const ApacMarineStatementInput& in) const;
    double rateLoadingByRoute(const ApacMarineStatementInput& in) const;
    double rateLoadingByClass(const ApacMarineStatementInput& in) const;
    double rateSurchargeByRoute(const ApacMarineStatementInput& in) const;
    double rateCommissionByRoute(const ApacMarineStatementInput& in) const;
    double rateBrokerageByClass(const ApacMarineStatementInput& in) const;
    double rateLevyByAge(const ApacMarineStatementInput& in) const;
    double rateExcess(const ApacMarineStatementInput& in) const;
    double rateExcessByRoute(const ApacMarineStatementInput& in) const;
    double rateBrokerageForTerm(const ApacMarineStatementInput& in) const;
    std::vector<std::string> validate(const ApacMarineStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
