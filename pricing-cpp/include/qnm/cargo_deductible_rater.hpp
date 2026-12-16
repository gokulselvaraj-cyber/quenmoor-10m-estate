// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo deductible inputs as supplied by the quoting front ends.
struct CargoDeductibleInput {
    std::string deductible_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    std::string created_by{};
    int container_count{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double rate_pct{};
};

/// CargoDeductibleRater loads cargo deductible so finance can reconcile.
class CargoDeductibleRater {
public:
    explicit CargoDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoDeductibleInput& in) const;
    double rateDiscountByRoute(const CargoDeductibleInput& in) const;
    double rateReserveByAge(const CargoDeductibleInput& in) const;
    double rateDiscountByClass(const CargoDeductibleInput& in) const;
    double rateExcessByRoute(const CargoDeductibleInput& in) const;
    std::vector<std::string> validate(const CargoDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
