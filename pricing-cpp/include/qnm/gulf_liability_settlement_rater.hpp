// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability settlement inputs as supplied by the quoting front ends.
struct GulfLiabilitySettlementInput {
    std::string settlement_no{};
    std::string liability_ref{};
    double sum_insured{};
    double reserve_amount{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string created_ts{};
    int line_count{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string cargo_class{};
};

/// GulfLiabilitySettlementRater allocates gulf liability settlement for the claims handler queue.
class GulfLiabilitySettlementRater {
public:
    explicit GulfLiabilitySettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilitySettlementInput& in) const;
    double rateLevy(const GulfLiabilitySettlementInput& in) const;
    double rateCommissionByRoute(const GulfLiabilitySettlementInput& in) const;
    double rateBrokerageByRoute(const GulfLiabilitySettlementInput& in) const;
    double rateDiscountForPeril(const GulfLiabilitySettlementInput& in) const;
    double rateSurchargeForPeril(const GulfLiabilitySettlementInput& in) const;
    double rateLevyByRoute(const GulfLiabilitySettlementInput& in) const;
    double rateReserveForPeril(const GulfLiabilitySettlementInput& in) const;
    std::vector<std::string> validate(const GulfLiabilitySettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
