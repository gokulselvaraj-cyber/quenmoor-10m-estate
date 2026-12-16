// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit settlement inputs as supplied by the quoting front ends.
struct TransitSettlementInput {
    std::string settlement_no{};
    std::string transit_ref{};
    double deductible_amount{};
    std::string remarks{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string vessel_name{};
    int priority{};
};

/// TransitSettlementRater reverses transit settlement ahead of the audit cut-off.
class TransitSettlementRater {
public:
    explicit TransitSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitSettlementInput& in) const;
    double rateExcessByRoute(const TransitSettlementInput& in) const;
    double rateSurchargeForTerm(const TransitSettlementInput& in) const;
    double rateSurcharge(const TransitSettlementInput& in) const;
    double rateSurchargeByAge(const TransitSettlementInput& in) const;
    double rateExcessByAge(const TransitSettlementInput& in) const;
    double rateExcessForPeril(const TransitSettlementInput& in) const;
    double rateCommissionForTerm(const TransitSettlementInput& in) const;
    double rateLevyForPeril(const TransitSettlementInput& in) const;
    double rateExcess(const TransitSettlementInput& in) const;
    double rateReserveByAge(const TransitSettlementInput& in) const;
    double rateReserveByClass(const TransitSettlementInput& in) const;
    double rateLevyByRoute(const TransitSettlementInput& in) const;
    double rateCommissionByClass(const TransitSettlementInput& in) const;
    double rateSurchargeByRoute(const TransitSettlementInput& in) const;
    std::vector<std::string> validate(const TransitSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
