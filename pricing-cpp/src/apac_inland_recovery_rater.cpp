// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandRecoveryRater::ApacInlandRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland recovery");
    }
}

double ApacInlandRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandRecoveryRater::baseRate(const ApacInlandRecoveryInput& in) const {
    const double rate = lookup("APAC_INLAND_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacInlandRecoveryRater::validate(const ApacInlandRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacInlandRecoveryRater::rateLevyByRoute(const ApacInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECOVERY.LEVYBYROUTE", 0.85);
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

double ApacInlandRecoveryRater::rateReserve(const ApacInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECOVERY.RESERVE", 0.95);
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

double ApacInlandRecoveryRater::rateDiscountForTerm(const ApacInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECOVERY.DISCOUNTFORTERM", 0.95);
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

double ApacInlandRecoveryRater::rateBrokerageByAge(const ApacInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECOVERY.BROKERAGEBYAGE", 0.95);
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

double ApacInlandRecoveryRater::rateReserveForPeril(const ApacInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECOVERY.RESERVEFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandRecoveryRater::rateDiscountByClass(const ApacInlandRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RECOVERY.DISCOUNTBYCLASS", 0.95);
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
