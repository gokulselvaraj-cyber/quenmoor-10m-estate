// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo limit inputs as supplied by the quoting front ends.
struct NordicCargoLimitInput {
    std::string limit_no{};
    std::string cargo_ref{};
    double deductible_amount{};
    std::string status_code{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string effective_date{};
    std::string settlement_date{};
    int quantity{};
    std::string currency_code{};
};

/// NordicCargoLimitRater recalculates nordic cargo limit for the monthly bordereau.
class NordicCargoLimitRater {
public:
    explicit NordicCargoLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoLimitInput& in) const;
    double rateLevy(const NordicCargoLimitInput& in) const;
    double rateDiscountForTerm(const NordicCargoLimitInput& in) const;
    double rateCommissionByAge(const NordicCargoLimitInput& in) const;
    double rateLoadingByRoute(const NordicCargoLimitInput& in) const;
    double rateExcessForPeril(const NordicCargoLimitInput& in) const;
    double rateBrokerageByAge(const NordicCargoLimitInput& in) const;
    double rateLevyByAge(const NordicCargoLimitInput& in) const;
    double rateLevyForPeril(const NordicCargoLimitInput& in) const;
    double rateCommissionForTerm(const NordicCargoLimitInput& in) const;
    double rateCommissionByClass(const NordicCargoLimitInput& in) const;
    double rateExcessByRoute(const NordicCargoLimitInput& in) const;
    double rateDiscountByAge(const NordicCargoLimitInput& in) const;
    double rateDiscountForPeril(const NordicCargoLimitInput& in) const;
    std::vector<std::string> validate(const NordicCargoLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
