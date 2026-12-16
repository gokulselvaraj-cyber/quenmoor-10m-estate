// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo claim inputs as supplied by the quoting front ends.
struct CargoClaimInput {
    std::string claim_no{};
    std::string cargo_ref{};
    int quantity{};
    int container_count{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string peril_code{};
    int priority{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string created_ts{};
    double tax_amount{};
};

/// CargoClaimRater reports on cargo claim for the quarter-end accrual.
class CargoClaimRater {
public:
    explicit CargoClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoClaimInput& in) const;
    double rateExcessByAge(const CargoClaimInput& in) const;
    double rateExcessByClass(const CargoClaimInput& in) const;
    double rateDiscountForTerm(const CargoClaimInput& in) const;
    double rateSurcharge(const CargoClaimInput& in) const;
    std::vector<std::string> validate(const CargoClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
