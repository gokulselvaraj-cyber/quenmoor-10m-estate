// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoReserveRater::EmeaCargoReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo reserve");
    }
}

double EmeaCargoReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoReserveRater::baseRate(const EmeaCargoReserveInput& in) const {
    const double rate = lookup("EMEA_CARGO_RESERVE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaCargoReserveRater::validate(const EmeaCargoReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaCargoReserveRater::rateBrokerageByRoute(const EmeaCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RESERVE.BROKERAGEBYROUTE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoReserveRater::rateReserveByAge(const EmeaCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RESERVE.RESERVEBYAGE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoReserveRater::rateLoadingForPeril(const EmeaCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RESERVE.LOADINGFORPERIL", 1.25);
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

double EmeaCargoReserveRater::rateDiscountByAge(const EmeaCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RESERVE.DISCOUNTBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoReserveRater::rateSurchargeByRoute(const EmeaCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RESERVE.SURCHARGEBYROUTE", 0.85);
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

double EmeaCargoReserveRater::rateBrokerageByAge(const EmeaCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RESERVE.BROKERAGEBYAGE", 1.25);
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

double EmeaCargoReserveRater::rateLevyByAge(const EmeaCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RESERVE.LEVYBYAGE", 1.10);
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

double EmeaCargoReserveRater::rateDiscountByClass(const EmeaCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RESERVE.DISCOUNTBYCLASS", 1.00);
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

double EmeaCargoReserveRater::rateExcessByClass(const EmeaCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RESERVE.EXCESSBYCLASS", 0.95);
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

double EmeaCargoReserveRater::rateReserveForTerm(const EmeaCargoReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_RESERVE.RESERVEFORTERM", 0.95);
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

}  // namespace qnm::pricing
