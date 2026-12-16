// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreReserveRater::ApacOffshoreReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore reserve");
    }
}

double ApacOffshoreReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreReserveRater::baseRate(const ApacOffshoreReserveInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacOffshoreReserveRater::validate(const ApacOffshoreReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacOffshoreReserveRater::rateSurchargeForPeril(const ApacOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RESERVE.SURCHARGEFORPERIL", 0.85);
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

double ApacOffshoreReserveRater::rateCommissionByRoute(const ApacOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RESERVE.COMMISSIONBYROUTE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreReserveRater::rateLevyByClass(const ApacOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RESERVE.LEVYBYCLASS", 1.00);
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

double ApacOffshoreReserveRater::rateCommissionByClass(const ApacOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RESERVE.COMMISSIONBYCLASS", 1.25);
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

double ApacOffshoreReserveRater::rateCommissionByAge(const ApacOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RESERVE.COMMISSIONBYAGE", 1.00);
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

double ApacOffshoreReserveRater::rateDiscountByAge(const ApacOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RESERVE.DISCOUNTBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreReserveRater::rateLevyForPeril(const ApacOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RESERVE.LEVYFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreReserveRater::rateCommissionForPeril(const ApacOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RESERVE.COMMISSIONFORPERIL", 1.00);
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

double ApacOffshoreReserveRater::rateCommissionForTerm(const ApacOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RESERVE.COMMISSIONFORTERM", 0.95);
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

double ApacOffshoreReserveRater::rateLoadingForTerm(const ApacOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RESERVE.LOADINGFORTERM", 1.10);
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

double ApacOffshoreReserveRater::rateLoadingByClass(const ApacOffshoreReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RESERVE.LOADINGBYCLASS", 0.85);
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
