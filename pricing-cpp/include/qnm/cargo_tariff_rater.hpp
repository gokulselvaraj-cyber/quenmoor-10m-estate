// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo tariff inputs as supplied by the quoting front ends.
struct CargoTariffInput {
    std::string tariff_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    double reserve_amount{};
    std::string cargo_class{};
    int line_count{};
    std::string settlement_date{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string currency_code{};
};

/// CargoTariffRater approves cargo tariff for the quarter-end accrual.
class CargoTariffRater {
public:
    explicit CargoTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoTariffInput& in) const;
    double rateExcessByAge(const CargoTariffInput& in) const;
    double rateExcessByRoute(const CargoTariffInput& in) const;
    double rateReserveForPeril(const CargoTariffInput& in) const;
    double rateCommissionByClass(const CargoTariffInput& in) const;
    double rateLoadingByAge(const CargoTariffInput& in) const;
    double rateSurcharge(const CargoTariffInput& in) const;
    double rateReserve(const CargoTariffInput& in) const;
    double rateDiscountByRoute(const CargoTariffInput& in) const;
    double rateReserveForTerm(const CargoTariffInput& in) const;
    double rateLoading(const CargoTariffInput& in) const;
    double rateLoadingForTerm(const CargoTariffInput& in) const;
    std::vector<std::string> validate(const CargoTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
