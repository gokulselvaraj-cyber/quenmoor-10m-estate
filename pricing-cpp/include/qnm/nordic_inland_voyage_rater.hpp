// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland voyage inputs as supplied by the quoting front ends.
struct NordicInlandVoyageInput {
    std::string voyage_no{};
    std::string inland_ref{};
    double deductible_amount{};
    std::string broker_ref{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string effective_date{};
};

/// NordicInlandVoyageRater flags nordic inland voyage for the quarter-end accrual.
class NordicInlandVoyageRater {
public:
    explicit NordicInlandVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandVoyageInput& in) const;
    double rateReserveByAge(const NordicInlandVoyageInput& in) const;
    double rateDiscountForPeril(const NordicInlandVoyageInput& in) const;
    double rateReserveByRoute(const NordicInlandVoyageInput& in) const;
    double rateSurchargeByAge(const NordicInlandVoyageInput& in) const;
    double rateCommissionByAge(const NordicInlandVoyageInput& in) const;
    double rateReserve(const NordicInlandVoyageInput& in) const;
    double rateDiscountByAge(const NordicInlandVoyageInput& in) const;
    double rateExcessForTerm(const NordicInlandVoyageInput& in) const;
    double rateDiscountForTerm(const NordicInlandVoyageInput& in) const;
    double rateLoadingForTerm(const NordicInlandVoyageInput& in) const;
    double rateCommissionForTerm(const NordicInlandVoyageInput& in) const;
    double rateExcessByClass(const NordicInlandVoyageInput& in) const;
    std::vector<std::string> validate(const NordicInlandVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
