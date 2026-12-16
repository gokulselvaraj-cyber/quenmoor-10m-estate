// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet settlement inputs as supplied by the quoting front ends.
struct AmerFleetSettlementInput {
    std::string settlement_no{};
    std::string fleet_ref{};
    double rate_pct{};
    std::string broker_ref{};
    int priority{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string currency_code{};
    int quantity{};
    std::string settlement_date{};
};

/// AmerFleetSettlementRater enriches amer fleet settlement when the surveyor report arrives.
class AmerFleetSettlementRater {
public:
    explicit AmerFleetSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetSettlementInput& in) const;
    double rateLevyByRoute(const AmerFleetSettlementInput& in) const;
    double rateCommissionForTerm(const AmerFleetSettlementInput& in) const;
    double rateLevyByClass(const AmerFleetSettlementInput& in) const;
    double rateExcessByRoute(const AmerFleetSettlementInput& in) const;
    double rateBrokerage(const AmerFleetSettlementInput& in) const;
    double rateCommissionByRoute(const AmerFleetSettlementInput& in) const;
    double rateExcess(const AmerFleetSettlementInput& in) const;
    double rateCommissionByClass(const AmerFleetSettlementInput& in) const;
    double rateBrokerageForPeril(const AmerFleetSettlementInput& in) const;
    double rateReserve(const AmerFleetSettlementInput& in) const;
    std::vector<std::string> validate(const AmerFleetSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
