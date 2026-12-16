// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo settlement inputs as supplied by the quoting front ends.
struct ApacCargoSettlementInput {
    std::string settlement_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    std::string currency_code{};
    int line_count{};
    double sum_insured{};
    double rate_pct{};
    std::string treaty_ref{};
    bool approved_flag{};
    double reserve_amount{};
    double net_amount{};
    std::string port_of_discharge{};
    double deductible_amount{};
};

/// ApacCargoSettlementRater reports on apac cargo settlement so finance can reconcile.
class ApacCargoSettlementRater {
public:
    explicit ApacCargoSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoSettlementInput& in) const;
    double rateSurchargeByClass(const ApacCargoSettlementInput& in) const;
    double rateLevyForPeril(const ApacCargoSettlementInput& in) const;
    double rateCommissionByAge(const ApacCargoSettlementInput& in) const;
    double rateLevy(const ApacCargoSettlementInput& in) const;
    double rateLoadingForPeril(const ApacCargoSettlementInput& in) const;
    double rateReserveByAge(const ApacCargoSettlementInput& in) const;
    double rateCommission(const ApacCargoSettlementInput& in) const;
    double rateExcess(const ApacCargoSettlementInput& in) const;
    double rateSurchargeForTerm(const ApacCargoSettlementInput& in) const;
    std::vector<std::string> validate(const ApacCargoSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
