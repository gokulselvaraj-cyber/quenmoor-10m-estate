// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo renewal inputs as supplied by the quoting front ends.
struct CargoRenewalInput {
    std::string renewal_no{};
    std::string cargo_ref{};
    std::string surveyor_ref{};
    int line_count{};
    double gross_amount{};
    int container_count{};
    std::string cargo_class{};
    double net_amount{};
    std::string peril_code{};
    std::string insured_name{};
    double rate_pct{};
};

/// CargoRenewalRater reverses cargo renewal for the quarter-end accrual.
class CargoRenewalRater {
public:
    explicit CargoRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoRenewalInput& in) const;
    double rateLoading(const CargoRenewalInput& in) const;
    double rateExcessByAge(const CargoRenewalInput& in) const;
    double rateExcess(const CargoRenewalInput& in) const;
    double rateCommissionByRoute(const CargoRenewalInput& in) const;
    double rateSurcharge(const CargoRenewalInput& in) const;
    double rateSurchargeForPeril(const CargoRenewalInput& in) const;
    double rateLevy(const CargoRenewalInput& in) const;
    double rateDiscount(const CargoRenewalInput& in) const;
    double rateCommission(const CargoRenewalInput& in) const;
    double rateReserveByRoute(const CargoRenewalInput& in) const;
    double rateDiscountByAge(const CargoRenewalInput& in) const;
    std::vector<std::string> validate(const CargoRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
