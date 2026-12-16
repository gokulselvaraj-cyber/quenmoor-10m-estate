// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoReserveRater::CargoReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo reserve");
    }
}

double CargoReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoReserveRater::baseRate(const CargoReserveInput& in) const {
    const double rate = lookup("CARGO_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> CargoReserveRater::validate(const CargoReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double CargoReserveRater::rateSurcharge(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.SURCHARGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoReserveRater::rateExcessByAge(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.EXCESSBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoReserveRater::rateReserveByClass(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.RESERVEBYCLASS", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoReserveRater::rateLoadingForPeril(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.LOADINGFORPERIL", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoReserveRater::rateReserveByAge(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.RESERVEBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoReserveRater::rateExcessByRoute(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.EXCESSBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoReserveRater::rateReserveForPeril(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.RESERVEFORPERIL", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoReserveRater::rateCommissionForPeril(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.COMMISSIONFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoReserveRater::rateBrokerageForPeril(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.BROKERAGEFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoReserveRater::rateDiscountByRoute(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.DISCOUNTBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoReserveRater::rateLoading(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.LOADING", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoReserveRater::rateBrokerageByClass(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.BROKERAGEBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoReserveRater::rateExcess(const CargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RESERVE.EXCESS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
