// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit settlement inputs as supplied by the quoting front ends.
struct AmerTransitSettlementInput {
    std::string settlement_no{};
    std::string transit_ref{};
    std::string created_ts{};
    std::string created_by{};
    int container_count{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    double gross_amount{};
    double reserve_amount{};
    std::string broker_ref{};
    double net_amount{};
};

/// AmerTransitSettlementRater posts amer transit settlement for the quarter-end accrual.
class AmerTransitSettlementRater {
public:
    explicit AmerTransitSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitSettlementInput& in) const;
    double rateDiscountForPeril(const AmerTransitSettlementInput& in) const;
    double rateLoadingForTerm(const AmerTransitSettlementInput& in) const;
    double rateExcessByAge(const AmerTransitSettlementInput& in) const;
    double rateBrokerageForPeril(const AmerTransitSettlementInput& in) const;
    double rateDiscountByRoute(const AmerTransitSettlementInput& in) const;
    double rateCommissionForPeril(const AmerTransitSettlementInput& in) const;
    double rateBrokerageByClass(const AmerTransitSettlementInput& in) const;
    double rateExcessForPeril(const AmerTransitSettlementInput& in) const;
    double rateDiscountForTerm(const AmerTransitSettlementInput& in) const;
    double rateCommissionByClass(const AmerTransitSettlementInput& in) const;
    std::vector<std::string> validate(const AmerTransitSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
