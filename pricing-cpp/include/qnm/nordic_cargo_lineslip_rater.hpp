// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo lineslip inputs as supplied by the quoting front ends.
struct NordicCargoLineslipInput {
    std::string lineslip_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    double sum_insured{};
    std::string settlement_date{};
    std::string cargo_class{};
    int priority{};
    double reserve_amount{};
    double deductible_amount{};
};

/// NordicCargoLineslipRater enriches nordic cargo lineslip once the treaty year rolls over.
class NordicCargoLineslipRater {
public:
    explicit NordicCargoLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoLineslipInput& in) const;
    double rateDiscountByClass(const NordicCargoLineslipInput& in) const;
    double rateCommissionByAge(const NordicCargoLineslipInput& in) const;
    double rateDiscountForTerm(const NordicCargoLineslipInput& in) const;
    double rateCommissionForPeril(const NordicCargoLineslipInput& in) const;
    double rateSurchargeByRoute(const NordicCargoLineslipInput& in) const;
    double rateSurchargeForPeril(const NordicCargoLineslipInput& in) const;
    double rateCommissionByRoute(const NordicCargoLineslipInput& in) const;
    double rateReserveForPeril(const NordicCargoLineslipInput& in) const;
    double rateLevyForTerm(const NordicCargoLineslipInput& in) const;
    double rateDiscountForPeril(const NordicCargoLineslipInput& in) const;
    std::vector<std::string> validate(const NordicCargoLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
