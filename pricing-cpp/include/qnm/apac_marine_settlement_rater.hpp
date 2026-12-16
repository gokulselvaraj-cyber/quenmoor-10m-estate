// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine settlement inputs as supplied by the quoting front ends.
struct ApacMarineSettlementInput {
    std::string settlement_no{};
    std::string marine_ref{};
    std::string broker_ref{};
    int quantity{};
    double sum_insured{};
    std::string status_code{};
    std::string updated_ts{};
    std::string port_of_loading{};
    double rate_pct{};
};

/// ApacMarineSettlementRater approves apac marine settlement ahead of the audit cut-off.
class ApacMarineSettlementRater {
public:
    explicit ApacMarineSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineSettlementInput& in) const;
    double rateDiscountByAge(const ApacMarineSettlementInput& in) const;
    double rateExcessForPeril(const ApacMarineSettlementInput& in) const;
    double rateCommission(const ApacMarineSettlementInput& in) const;
    double rateReserveForTerm(const ApacMarineSettlementInput& in) const;
    double rateDiscountForTerm(const ApacMarineSettlementInput& in) const;
    double rateExcessByRoute(const ApacMarineSettlementInput& in) const;
    double rateLoadingForPeril(const ApacMarineSettlementInput& in) const;
    double rateBrokerage(const ApacMarineSettlementInput& in) const;
    double rateBrokerageByRoute(const ApacMarineSettlementInput& in) const;
    double rateLoadingByRoute(const ApacMarineSettlementInput& in) const;
    std::vector<std::string> validate(const ApacMarineSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
