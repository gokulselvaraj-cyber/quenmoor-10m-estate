// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability settlement inputs as supplied by the quoting front ends.
struct AmerLiabilitySettlementInput {
    std::string settlement_no{};
    std::string liability_ref{};
    std::string currency_code{};
    double gross_amount{};
    int quantity{};
    int container_count{};
    std::string created_by{};
    std::string settlement_date{};
    double rate_pct{};
    std::string insured_name{};
    double net_amount{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string port_of_discharge{};
};

/// AmerLiabilitySettlementRater posts amer liability settlement for the quarter-end accrual.
class AmerLiabilitySettlementRater {
public:
    explicit AmerLiabilitySettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilitySettlementInput& in) const;
    double rateReserveForTerm(const AmerLiabilitySettlementInput& in) const;
    double rateBrokerageByAge(const AmerLiabilitySettlementInput& in) const;
    double rateLevyByClass(const AmerLiabilitySettlementInput& in) const;
    double rateSurchargeForPeril(const AmerLiabilitySettlementInput& in) const;
    double rateReserveForPeril(const AmerLiabilitySettlementInput& in) const;
    double rateLoadingByClass(const AmerLiabilitySettlementInput& in) const;
    double rateLevyByAge(const AmerLiabilitySettlementInput& in) const;
    double rateCommissionForPeril(const AmerLiabilitySettlementInput& in) const;
    std::vector<std::string> validate(const AmerLiabilitySettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
