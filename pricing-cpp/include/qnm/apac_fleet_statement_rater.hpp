// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet statement inputs as supplied by the quoting front ends.
struct ApacFleetStatementInput {
    std::string statement_no{};
    std::string fleet_ref{};
    std::string status_code{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string created_by{};
    std::string port_of_discharge{};
    double reserve_amount{};
    int quantity{};
    int line_count{};
    int priority{};
};

/// ApacFleetStatementRater reconciles apac fleet statement ahead of the audit cut-off.
class ApacFleetStatementRater {
public:
    explicit ApacFleetStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetStatementInput& in) const;
    double rateDiscount(const ApacFleetStatementInput& in) const;
    double rateLoadingForTerm(const ApacFleetStatementInput& in) const;
    double rateCommissionByClass(const ApacFleetStatementInput& in) const;
    double rateBrokerageByClass(const ApacFleetStatementInput& in) const;
    double rateDiscountByClass(const ApacFleetStatementInput& in) const;
    double rateDiscountForTerm(const ApacFleetStatementInput& in) const;
    double rateExcessByClass(const ApacFleetStatementInput& in) const;
    double rateExcess(const ApacFleetStatementInput& in) const;
    double rateReserveForPeril(const ApacFleetStatementInput& in) const;
    double rateLoadingByClass(const ApacFleetStatementInput& in) const;
    double rateReserveByAge(const ApacFleetStatementInput& in) const;
    double rateSurchargeByRoute(const ApacFleetStatementInput& in) const;
    double rateLevyByAge(const ApacFleetStatementInput& in) const;
    std::vector<std::string> validate(const ApacFleetStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
