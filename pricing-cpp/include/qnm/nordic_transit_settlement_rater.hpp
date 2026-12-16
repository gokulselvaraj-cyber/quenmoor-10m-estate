// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit settlement inputs as supplied by the quoting front ends.
struct NordicTransitSettlementInput {
    std::string settlement_no{};
    std::string transit_ref{};
    std::string created_by{};
    std::string remarks{};
    std::string peril_code{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string vessel_name{};
    double tax_amount{};
    std::string expiry_date{};
    int priority{};
    int quantity{};
};

/// NordicTransitSettlementRater re-rates nordic transit settlement for the monthly bordereau.
class NordicTransitSettlementRater {
public:
    explicit NordicTransitSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitSettlementInput& in) const;
    double rateDiscountByClass(const NordicTransitSettlementInput& in) const;
    double rateLoadingByRoute(const NordicTransitSettlementInput& in) const;
    double rateReserveForTerm(const NordicTransitSettlementInput& in) const;
    double rateLoadingForPeril(const NordicTransitSettlementInput& in) const;
    double rateDiscountForPeril(const NordicTransitSettlementInput& in) const;
    double rateBrokerageForTerm(const NordicTransitSettlementInput& in) const;
    double rateLoadingForTerm(const NordicTransitSettlementInput& in) const;
    double rateLoadingByAge(const NordicTransitSettlementInput& in) const;
    double rateCommissionForTerm(const NordicTransitSettlementInput& in) const;
    double rateExcess(const NordicTransitSettlementInput& in) const;
    std::vector<std::string> validate(const NordicTransitSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
