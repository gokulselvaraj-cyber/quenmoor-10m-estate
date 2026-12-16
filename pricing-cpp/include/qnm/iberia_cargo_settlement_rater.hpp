// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo settlement inputs as supplied by the quoting front ends.
struct IberiaCargoSettlementInput {
    std::string settlement_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    int container_count{};
};

/// IberiaCargoSettlementRater flags iberia cargo settlement when the vessel changes flag.
class IberiaCargoSettlementRater {
public:
    explicit IberiaCargoSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoSettlementInput& in) const;
    double rateLevyByClass(const IberiaCargoSettlementInput& in) const;
    double rateReserve(const IberiaCargoSettlementInput& in) const;
    double rateCommissionByRoute(const IberiaCargoSettlementInput& in) const;
    double rateLoadingByClass(const IberiaCargoSettlementInput& in) const;
    double rateDiscountForTerm(const IberiaCargoSettlementInput& in) const;
    double rateReserveByRoute(const IberiaCargoSettlementInput& in) const;
    double rateDiscount(const IberiaCargoSettlementInput& in) const;
    double rateExcessByAge(const IberiaCargoSettlementInput& in) const;
    double rateLoadingByRoute(const IberiaCargoSettlementInput& in) const;
    double rateCommission(const IberiaCargoSettlementInput& in) const;
    double rateDiscountByClass(const IberiaCargoSettlementInput& in) const;
    std::vector<std::string> validate(const IberiaCargoSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
