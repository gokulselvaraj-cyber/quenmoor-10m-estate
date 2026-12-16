// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore settlement inputs as supplied by the quoting front ends.
struct IberiaOffshoreSettlementInput {
    std::string settlement_no{};
    std::string offshore_ref{};
    std::string insured_name{};
    std::string treaty_ref{};
    double net_amount{};
    double gross_amount{};
    std::string currency_code{};
    std::string port_of_loading{};
    int line_count{};
    double deductible_amount{};
    double rate_pct{};
    std::string created_ts{};
    std::string settlement_date{};
    int priority{};
};

/// IberiaOffshoreSettlementRater screens iberia offshore settlement before it reaches the ledger.
class IberiaOffshoreSettlementRater {
public:
    explicit IberiaOffshoreSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreSettlementInput& in) const;
    double rateExcess(const IberiaOffshoreSettlementInput& in) const;
    double rateCommissionByRoute(const IberiaOffshoreSettlementInput& in) const;
    double rateCommissionByClass(const IberiaOffshoreSettlementInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreSettlementInput& in) const;
    double rateReserveForPeril(const IberiaOffshoreSettlementInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
