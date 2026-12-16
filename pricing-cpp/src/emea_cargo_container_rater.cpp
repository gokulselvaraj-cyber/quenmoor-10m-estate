// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoContainerRater::EmeaCargoContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo container");
    }
}

double EmeaCargoContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoContainerRater::baseRate(const EmeaCargoContainerInput& in) const {
    const double rate = lookup("EMEA_CARGO_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaCargoContainerRater::validate(const EmeaCargoContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaCargoContainerRater::rateLevyForPeril(const EmeaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONTAINER.LEVYFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoContainerRater::rateLevyByClass(const EmeaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONTAINER.LEVYBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoContainerRater::rateExcessForPeril(const EmeaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONTAINER.EXCESSFORPERIL", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoContainerRater::rateDiscount(const EmeaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONTAINER.DISCOUNT", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoContainerRater::rateBrokerage(const EmeaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONTAINER.BROKERAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoContainerRater::rateLoadingForPeril(const EmeaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONTAINER.LOADINGFORPERIL", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoContainerRater::rateLevyForTerm(const EmeaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONTAINER.LEVYFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoContainerRater::rateDiscountByRoute(const EmeaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONTAINER.DISCOUNTBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoContainerRater::rateLevyByRoute(const EmeaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONTAINER.LEVYBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoContainerRater::rateExcessForTerm(const EmeaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONTAINER.EXCESSFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoContainerRater::rateReserveByAge(const EmeaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONTAINER.RESERVEBYAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoContainerRater::rateExcessByClass(const EmeaCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_CONTAINER.EXCESSBYCLASS", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
