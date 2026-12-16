// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoContainerRater::CargoContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo container");
    }
}

double CargoContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoContainerRater::baseRate(const CargoContainerInput& in) const {
    const double rate = lookup("CARGO_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> CargoContainerRater::validate(const CargoContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double CargoContainerRater::rateSurchargeForTerm(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.SURCHARGEFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoContainerRater::rateCommissionByAge(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.COMMISSIONBYAGE", 0.95);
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

double CargoContainerRater::rateDiscount(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.DISCOUNT", 0.85);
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

double CargoContainerRater::rateDiscountByClass(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.DISCOUNTBYCLASS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoContainerRater::rateLevyByClass(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.LEVYBYCLASS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoContainerRater::rateCommissionByClass(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.COMMISSIONBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoContainerRater::rateReserveForPeril(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.RESERVEFORPERIL", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoContainerRater::rateBrokerage(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.BROKERAGE", 0.95);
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

double CargoContainerRater::rateExcessByRoute(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.EXCESSBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoContainerRater::rateReserveForTerm(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.RESERVEFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoContainerRater::rateLevyByRoute(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.LEVYBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoContainerRater::rateReserveByClass(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.RESERVEBYCLASS", 1.10);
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

double CargoContainerRater::rateLevyForPeril(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.LEVYFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoContainerRater::rateLevyForTerm(const CargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CONTAINER.LEVYFORTERM", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
