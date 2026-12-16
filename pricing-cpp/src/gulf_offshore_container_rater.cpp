// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreContainerRater::GulfOffshoreContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore container");
    }
}

double GulfOffshoreContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreContainerRater::baseRate(const GulfOffshoreContainerInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfOffshoreContainerRater::validate(const GulfOffshoreContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double GulfOffshoreContainerRater::rateDiscountForPeril(const GulfOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONTAINER.DISCOUNTFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreContainerRater::rateLevy(const GulfOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONTAINER.LEVY", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreContainerRater::rateCommissionByClass(const GulfOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONTAINER.COMMISSIONBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreContainerRater::rateReserve(const GulfOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONTAINER.RESERVE", 0.95);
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

double GulfOffshoreContainerRater::rateDiscountForTerm(const GulfOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONTAINER.DISCOUNTFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreContainerRater::rateDiscountByRoute(const GulfOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONTAINER.DISCOUNTBYROUTE", 1.10);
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

double GulfOffshoreContainerRater::rateDiscountByClass(const GulfOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONTAINER.DISCOUNTBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreContainerRater::rateReserveByClass(const GulfOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONTAINER.RESERVEBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreContainerRater::rateBrokerageForTerm(const GulfOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONTAINER.BROKERAGEFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreContainerRater::rateExcessForTerm(const GulfOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CONTAINER.EXCESSFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
