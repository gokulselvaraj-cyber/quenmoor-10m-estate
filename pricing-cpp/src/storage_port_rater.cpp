// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StoragePortRater::StoragePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage port");
    }
}

double StoragePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StoragePortRater::baseRate(const StoragePortInput& in) const {
    const double rate = lookup("STORAGE_PORT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> StoragePortRater::validate(const StoragePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double StoragePortRater::rateDiscountByAge(const StoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PORT.DISCOUNTBYAGE", 0.95);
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

double StoragePortRater::rateReserve(const StoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PORT.RESERVE", 1.25);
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

double StoragePortRater::rateCommissionByClass(const StoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PORT.COMMISSIONBYCLASS", 1.10);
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

double StoragePortRater::rateLoadingByAge(const StoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PORT.LOADINGBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePortRater::rateDiscountByClass(const StoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PORT.DISCOUNTBYCLASS", 0.85);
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

double StoragePortRater::rateBrokerageByClass(const StoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PORT.BROKERAGEBYCLASS", 1.00);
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

double StoragePortRater::rateDiscount(const StoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PORT.DISCOUNT", 1.10);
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

double StoragePortRater::rateLevyForPeril(const StoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PORT.LEVYFORPERIL", 1.25);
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

double StoragePortRater::rateExcessByRoute(const StoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PORT.EXCESSBYROUTE", 0.85);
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

double StoragePortRater::rateLevyByRoute(const StoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PORT.LEVYBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StoragePortRater::rateCommissionByRoute(const StoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PORT.COMMISSIONBYROUTE", 0.95);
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

double StoragePortRater::rateBrokerageForPeril(const StoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_PORT.BROKERAGEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
