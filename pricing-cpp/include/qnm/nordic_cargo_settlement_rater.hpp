// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo settlement inputs as supplied by the quoting front ends.
struct NordicCargoSettlementInput {
    std::string settlement_no{};
    std::string cargo_ref{};
    std::string contact_email{};
    std::string surveyor_ref{};
    double sum_insured{};
    int line_count{};
    std::string country_code{};
    bool lien_flag{};
    double net_amount{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string remarks{};
    int quantity{};
    double deductible_amount{};
};

/// NordicCargoSettlementRater allocates nordic cargo settlement for the monthly bordereau.
class NordicCargoSettlementRater {
public:
    explicit NordicCargoSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoSettlementInput& in) const;
    double rateDiscountByRoute(const NordicCargoSettlementInput& in) const;
    double rateBrokerageByRoute(const NordicCargoSettlementInput& in) const;
    double rateLevyByRoute(const NordicCargoSettlementInput& in) const;
    double rateDiscountForPeril(const NordicCargoSettlementInput& in) const;
    double rateReserveByClass(const NordicCargoSettlementInput& in) const;
    double rateBrokerageByAge(const NordicCargoSettlementInput& in) const;
    double rateBrokerageForTerm(const NordicCargoSettlementInput& in) const;
    double rateLoadingForPeril(const NordicCargoSettlementInput& in) const;
    double rateExcess(const NordicCargoSettlementInput& in) const;
    double rateLevyByAge(const NordicCargoSettlementInput& in) const;
    double rateLevyForPeril(const NordicCargoSettlementInput& in) const;
    double rateLoadingByRoute(const NordicCargoSettlementInput& in) const;
    double rateReserve(const NordicCargoSettlementInput& in) const;
    std::vector<std::string> validate(const NordicCargoSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
