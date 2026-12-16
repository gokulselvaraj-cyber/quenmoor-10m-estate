// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoTariffRater::CargoTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo tariff");
    }
}

double CargoTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoTariffRater::baseRate(const CargoTariffInput& in) const {
    const double rate = lookup("CARGO_TARIFF.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> CargoTariffRater::validate(const CargoTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double CargoTariffRater::rateExcessByAge(const CargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TARIFF.EXCESSBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTariffRater::rateExcessByRoute(const CargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TARIFF.EXCESSBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTariffRater::rateReserveForPeril(const CargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TARIFF.RESERVEFORPERIL", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTariffRater::rateCommissionByClass(const CargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TARIFF.COMMISSIONBYCLASS", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTariffRater::rateLoadingByAge(const CargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TARIFF.LOADINGBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTariffRater::rateSurcharge(const CargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TARIFF.SURCHARGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTariffRater::rateReserve(const CargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TARIFF.RESERVE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTariffRater::rateDiscountByRoute(const CargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TARIFF.DISCOUNTBYROUTE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTariffRater::rateReserveForTerm(const CargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TARIFF.RESERVEFORTERM", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTariffRater::rateLoading(const CargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TARIFF.LOADING", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTariffRater::rateLoadingForTerm(const CargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TARIFF.LOADINGFORTERM", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
