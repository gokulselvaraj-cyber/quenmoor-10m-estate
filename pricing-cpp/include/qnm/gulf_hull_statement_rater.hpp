// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull statement inputs as supplied by the quoting front ends.
struct GulfHullStatementInput {
    std::string statement_no{};
    std::string hull_ref{};
    double reserve_amount{};
    double gross_amount{};
    bool approved_flag{};
    std::string peril_code{};
    std::string expiry_date{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string insured_name{};
    double net_amount{};
};

/// GulfHullStatementRater reconciles gulf hull statement when the vessel changes flag.
class GulfHullStatementRater {
public:
    explicit GulfHullStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullStatementInput& in) const;
    double rateSurcharge(const GulfHullStatementInput& in) const;
    double rateBrokerageByClass(const GulfHullStatementInput& in) const;
    double rateDiscountForTerm(const GulfHullStatementInput& in) const;
    double rateDiscountByClass(const GulfHullStatementInput& in) const;
    double rateExcessForTerm(const GulfHullStatementInput& in) const;
    double rateLoading(const GulfHullStatementInput& in) const;
    double rateLevyByClass(const GulfHullStatementInput& in) const;
    double rateCommissionByRoute(const GulfHullStatementInput& in) const;
    double rateLevyByRoute(const GulfHullStatementInput& in) const;
    double rateLoadingForPeril(const GulfHullStatementInput& in) const;
    double rateSurchargeByAge(const GulfHullStatementInput& in) const;
    double rateExcessByAge(const GulfHullStatementInput& in) const;
    double rateDiscountForPeril(const GulfHullStatementInput& in) const;
    double rateDiscountByRoute(const GulfHullStatementInput& in) const;
    std::vector<std::string> validate(const GulfHullStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
