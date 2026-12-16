// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreReserveRater::OffshoreReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore reserve");
    }
}

double OffshoreReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreReserveRater::baseRate(const OffshoreReserveInput& in) const {
    const double rate = lookup("OFFSHORE_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> OffshoreReserveRater::validate(const OffshoreReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double OffshoreReserveRater::rateLoadingByAge(const OffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RESERVE.LOADINGBYAGE", 1.10);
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

double OffshoreReserveRater::rateDiscountByClass(const OffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RESERVE.DISCOUNTBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReserveRater::rateReserveByClass(const OffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RESERVE.RESERVEBYCLASS", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReserveRater::rateReserveForPeril(const OffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RESERVE.RESERVEFORPERIL", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReserveRater::rateSurchargeForTerm(const OffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RESERVE.SURCHARGEFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReserveRater::rateDiscount(const OffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RESERVE.DISCOUNT", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReserveRater::rateSurchargeByClass(const OffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RESERVE.SURCHARGEBYCLASS", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReserveRater::rateDiscountByAge(const OffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RESERVE.DISCOUNTBYAGE", 0.85);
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

double OffshoreReserveRater::rateSurchargeForPeril(const OffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RESERVE.SURCHARGEFORPERIL", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReserveRater::rateDiscountForPeril(const OffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_RESERVE.DISCOUNTFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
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
