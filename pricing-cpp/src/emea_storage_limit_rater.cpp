// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_limit_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageLimitRater::EmeaStorageLimitRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage limit");
    }
}

double EmeaStorageLimitRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageLimitRater::baseRate(const EmeaStorageLimitInput& in) const {
    const double rate = lookup("EMEA_STORAGE_LIMIT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaStorageLimitRater::validate(const EmeaStorageLimitInput& in) const {
    std::vector<std::string> problems;
    if (in.limit_no.empty()) problems.emplace_back("limit no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaStorageLimitRater::rateLoadingByRoute(const EmeaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LIMIT.LOADINGBYROUTE", 1.25);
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

double EmeaStorageLimitRater::rateExcess(const EmeaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LIMIT.EXCESS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageLimitRater::rateDiscountForTerm(const EmeaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LIMIT.DISCOUNTFORTERM", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageLimitRater::rateReserveByRoute(const EmeaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LIMIT.RESERVEBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageLimitRater::rateDiscount(const EmeaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LIMIT.DISCOUNT", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageLimitRater::rateSurchargeByRoute(const EmeaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LIMIT.SURCHARGEBYROUTE", 1.00);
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

double EmeaStorageLimitRater::rateSurchargeByClass(const EmeaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LIMIT.SURCHARGEBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageLimitRater::rateReserveForPeril(const EmeaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LIMIT.RESERVEFORPERIL", 1.00);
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

double EmeaStorageLimitRater::rateLevy(const EmeaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LIMIT.LEVY", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageLimitRater::rateBrokerageByClass(const EmeaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LIMIT.BROKERAGEBYCLASS", 1.25);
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

double EmeaStorageLimitRater::rateExcessByClass(const EmeaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LIMIT.EXCESSBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageLimitRater::rateDiscountByAge(const EmeaStorageLimitInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_LIMIT.DISCOUNTBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
