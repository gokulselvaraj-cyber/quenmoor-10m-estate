// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo peril inputs as supplied by the quoting front ends.
struct CargoPerilInput {
    std::string peril_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    std::string port_of_loading{};
    std::string status_code{};
    double gross_weight_kg{};
    int line_count{};
    std::string voyage_ref{};
    std::string created_ts{};
    double rate_pct{};
};

/// CargoPerilRater enriches cargo peril for the quarter-end accrual.
class CargoPerilRater {
public:
    explicit CargoPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoPerilInput& in) const;
    double rateSurchargeByClass(const CargoPerilInput& in) const;
    double rateSurcharge(const CargoPerilInput& in) const;
    double rateReserveForTerm(const CargoPerilInput& in) const;
    double rateReserveByClass(const CargoPerilInput& in) const;
    double rateCommissionForTerm(const CargoPerilInput& in) const;
    double rateCommissionByRoute(const CargoPerilInput& in) const;
    double rateExcessForTerm(const CargoPerilInput& in) const;
    double rateDiscountByClass(const CargoPerilInput& in) const;
    double rateDiscount(const CargoPerilInput& in) const;
    double rateExcessForPeril(const CargoPerilInput& in) const;
    std::vector<std::string> validate(const CargoPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
