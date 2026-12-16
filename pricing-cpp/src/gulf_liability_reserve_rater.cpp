// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityReserveRater::GulfLiabilityReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability reserve");
    }
}

double GulfLiabilityReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityReserveRater::baseRate(const GulfLiabilityReserveInput& in) const {
    const double rate = lookup("GULF_LIABILITY_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfLiabilityReserveRater::validate(const GulfLiabilityReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double GulfLiabilityReserveRater::rateLevyByRoute(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.LEVYBYROUTE", 0.95);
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

double GulfLiabilityReserveRater::rateLoading(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.LOADING", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityReserveRater::rateBrokerageForTerm(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.BROKERAGEFORTERM", 1.10);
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

double GulfLiabilityReserveRater::rateBrokerageByClass(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.BROKERAGEBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityReserveRater::rateExcessByClass(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.EXCESSBYCLASS", 1.00);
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

double GulfLiabilityReserveRater::rateDiscountByRoute(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.DISCOUNTBYROUTE", 1.00);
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

double GulfLiabilityReserveRater::rateExcessForTerm(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.EXCESSFORTERM", 0.85);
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

double GulfLiabilityReserveRater::rateLevy(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.LEVY", 0.95);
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

double GulfLiabilityReserveRater::rateLevyForPeril(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.LEVYFORPERIL", 1.00);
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

double GulfLiabilityReserveRater::rateCommissionByClass(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.COMMISSIONBYCLASS", 0.85);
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

double GulfLiabilityReserveRater::rateExcess(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.EXCESS", 1.25);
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

double GulfLiabilityReserveRater::rateDiscountForPeril(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.DISCOUNTFORPERIL", 0.95);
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

double GulfLiabilityReserveRater::rateReserveByClass(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.RESERVEBYCLASS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityReserveRater::rateLevyByClass(const GulfLiabilityReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_RESERVE.LEVYBYCLASS", 1.00);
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

}  // namespace qnm::pricing
