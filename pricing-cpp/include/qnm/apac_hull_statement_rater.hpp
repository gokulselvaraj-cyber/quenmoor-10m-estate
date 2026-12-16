// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull statement inputs as supplied by the quoting front ends.
struct ApacHullStatementInput {
    std::string statement_no{};
    std::string hull_ref{};
    std::string created_by{};
    int quantity{};
    int container_count{};
    int line_count{};
    std::string settlement_date{};
    double rate_pct{};
    std::string voyage_ref{};
    bool cancelled_flag{};
};

/// ApacHullStatementRater extracts apac hull statement after the broker amends the slip.
class ApacHullStatementRater {
public:
    explicit ApacHullStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullStatementInput& in) const;
    double rateLevyForPeril(const ApacHullStatementInput& in) const;
    double rateLoading(const ApacHullStatementInput& in) const;
    double rateReserveByClass(const ApacHullStatementInput& in) const;
    double rateExcessByRoute(const ApacHullStatementInput& in) const;
    double rateLoadingByAge(const ApacHullStatementInput& in) const;
    double rateDiscountByAge(const ApacHullStatementInput& in) const;
    double rateDiscount(const ApacHullStatementInput& in) const;
    double rateBrokerageForTerm(const ApacHullStatementInput& in) const;
    double rateExcessByAge(const ApacHullStatementInput& in) const;
    std::vector<std::string> validate(const ApacHullStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
