// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo treaty inputs as supplied by the quoting front ends.
struct CargoTreatyInput {
    std::string treaty_no{};
    std::string cargo_ref{};
    std::string created_ts{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string updated_ts{};
    double rate_pct{};
    double reserve_amount{};
};

/// CargoTreatyRater archives cargo treaty for the quarter-end accrual.
class CargoTreatyRater {
public:
    explicit CargoTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoTreatyInput& in) const;
    double rateLevyForTerm(const CargoTreatyInput& in) const;
    double rateSurchargeForPeril(const CargoTreatyInput& in) const;
    double rateBrokerageByClass(const CargoTreatyInput& in) const;
    double rateLoadingForTerm(const CargoTreatyInput& in) const;
    double rateLevyByAge(const CargoTreatyInput& in) const;
    double rateLevyByClass(const CargoTreatyInput& in) const;
    double rateLevy(const CargoTreatyInput& in) const;
    double rateBrokerage(const CargoTreatyInput& in) const;
    double rateDiscountByAge(const CargoTreatyInput& in) const;
    double rateCommissionForTerm(const CargoTreatyInput& in) const;
    double rateDiscountForPeril(const CargoTreatyInput& in) const;
    double rateReserveForTerm(const CargoTreatyInput& in) const;
    double rateSurchargeByClass(const CargoTreatyInput& in) const;
    double rateBrokerageByAge(const CargoTreatyInput& in) const;
    std::vector<std::string> validate(const CargoTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
