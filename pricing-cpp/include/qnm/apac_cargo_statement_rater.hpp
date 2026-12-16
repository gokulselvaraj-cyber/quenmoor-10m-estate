// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo statement inputs as supplied by the quoting front ends.
struct ApacCargoStatementInput {
    std::string statement_no{};
    std::string cargo_ref{};
    double sum_insured{};
    int line_count{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string updated_ts{};
    int quantity{};
    double reserve_amount{};
    double deductible_amount{};
    std::string port_of_discharge{};
};

/// ApacCargoStatementRater approves apac cargo statement so finance can reconcile.
class ApacCargoStatementRater {
public:
    explicit ApacCargoStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoStatementInput& in) const;
    double rateDiscount(const ApacCargoStatementInput& in) const;
    double rateCommissionForPeril(const ApacCargoStatementInput& in) const;
    double rateReserveForTerm(const ApacCargoStatementInput& in) const;
    double rateReserve(const ApacCargoStatementInput& in) const;
    double rateReserveByClass(const ApacCargoStatementInput& in) const;
    double rateLoadingForPeril(const ApacCargoStatementInput& in) const;
    double rateBrokerageForPeril(const ApacCargoStatementInput& in) const;
    double rateSurchargeByClass(const ApacCargoStatementInput& in) const;
    double rateLoadingByRoute(const ApacCargoStatementInput& in) const;
    double rateExcessByClass(const ApacCargoStatementInput& in) const;
    double rateDiscountByClass(const ApacCargoStatementInput& in) const;
    double rateLevyByRoute(const ApacCargoStatementInput& in) const;
    double rateDiscountByRoute(const ApacCargoStatementInput& in) const;
    double rateReserveByAge(const ApacCargoStatementInput& in) const;
    std::vector<std::string> validate(const ApacCargoStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
