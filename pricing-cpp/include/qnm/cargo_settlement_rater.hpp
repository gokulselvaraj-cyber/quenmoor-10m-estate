// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo settlement inputs as supplied by the quoting front ends.
struct CargoSettlementInput {
    std::string settlement_no{};
    std::string cargo_ref{};
    double sum_insured{};
    std::string voyage_ref{};
    double tax_amount{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string treaty_ref{};
    double deductible_amount{};
};

/// CargoSettlementRater recalculates cargo settlement when the vessel changes flag.
class CargoSettlementRater {
public:
    explicit CargoSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoSettlementInput& in) const;
    double rateLoadingForPeril(const CargoSettlementInput& in) const;
    double rateSurchargeForTerm(const CargoSettlementInput& in) const;
    double rateExcessByRoute(const CargoSettlementInput& in) const;
    double rateDiscountByClass(const CargoSettlementInput& in) const;
    double rateReserveByRoute(const CargoSettlementInput& in) const;
    double rateCommissionByAge(const CargoSettlementInput& in) const;
    double rateBrokerageByRoute(const CargoSettlementInput& in) const;
    double rateLoading(const CargoSettlementInput& in) const;
    std::vector<std::string> validate(const CargoSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
