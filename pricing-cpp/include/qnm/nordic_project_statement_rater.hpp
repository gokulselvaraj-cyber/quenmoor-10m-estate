// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project statement inputs as supplied by the quoting front ends.
struct NordicProjectStatementInput {
    std::string statement_no{};
    std::string project_ref{};
    double deductible_amount{};
    std::string currency_code{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string settlement_date{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string effective_date{};
    int line_count{};
    std::string created_by{};
    double tax_amount{};
};

/// NordicProjectStatementRater reports on nordic project statement so finance can reconcile.
class NordicProjectStatementRater {
public:
    explicit NordicProjectStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectStatementInput& in) const;
    double rateLoadingForTerm(const NordicProjectStatementInput& in) const;
    double rateExcessByAge(const NordicProjectStatementInput& in) const;
    double rateCommissionForTerm(const NordicProjectStatementInput& in) const;
    double rateLoading(const NordicProjectStatementInput& in) const;
    double rateDiscount(const NordicProjectStatementInput& in) const;
    double rateSurchargeForPeril(const NordicProjectStatementInput& in) const;
    double rateBrokerageByClass(const NordicProjectStatementInput& in) const;
    double rateReserveForTerm(const NordicProjectStatementInput& in) const;
    double rateReserveByClass(const NordicProjectStatementInput& in) const;
    double rateReserveForPeril(const NordicProjectStatementInput& in) const;
    double rateSurcharge(const NordicProjectStatementInput& in) const;
    std::vector<std::string> validate(const NordicProjectStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
