// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetLineslipRater::EmeaFleetLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet lineslip");
    }
}

double EmeaFleetLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetLineslipRater::baseRate(const EmeaFleetLineslipInput& in) const {
    const double rate = lookup("EMEA_FLEET_LINESLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaFleetLineslipRater::validate(const EmeaFleetLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaFleetLineslipRater::rateLoadingForPeril(const EmeaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LINESLIP.LOADINGFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetLineslipRater::rateSurchargeForTerm(const EmeaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LINESLIP.SURCHARGEFORTERM", 0.85);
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

double EmeaFleetLineslipRater::rateCommissionByClass(const EmeaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LINESLIP.COMMISSIONBYCLASS", 1.00);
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

double EmeaFleetLineslipRater::rateLoadingByRoute(const EmeaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LINESLIP.LOADINGBYROUTE", 1.25);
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

double EmeaFleetLineslipRater::rateDiscountForTerm(const EmeaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LINESLIP.DISCOUNTFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetLineslipRater::rateSurchargeByAge(const EmeaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LINESLIP.SURCHARGEBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetLineslipRater::rateCommissionForPeril(const EmeaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LINESLIP.COMMISSIONFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetLineslipRater::rateExcessByClass(const EmeaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LINESLIP.EXCESSBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetLineslipRater::rateLevyByAge(const EmeaFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_LINESLIP.LEVYBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
