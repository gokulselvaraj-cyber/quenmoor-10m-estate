// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStoragePortRater::EmeaStoragePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage port");
    }
}

double EmeaStoragePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStoragePortRater::baseRate(const EmeaStoragePortInput& in) const {
    const double rate = lookup("EMEA_STORAGE_PORT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaStoragePortRater::validate(const EmeaStoragePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaStoragePortRater::rateDiscountForTerm(const EmeaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PORT.DISCOUNTFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePortRater::rateReserve(const EmeaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PORT.RESERVE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePortRater::rateLoadingForPeril(const EmeaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PORT.LOADINGFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePortRater::rateReserveForTerm(const EmeaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PORT.RESERVEFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePortRater::rateBrokerageByRoute(const EmeaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PORT.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePortRater::rateSurchargeByRoute(const EmeaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PORT.SURCHARGEBYROUTE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePortRater::rateBrokerage(const EmeaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PORT.BROKERAGE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePortRater::rateLevyByClass(const EmeaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PORT.LEVYBYCLASS", 1.10);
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

double EmeaStoragePortRater::rateLoadingForTerm(const EmeaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PORT.LOADINGFORTERM", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePortRater::rateLevy(const EmeaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PORT.LEVY", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStoragePortRater::rateExcessByRoute(const EmeaStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PORT.EXCESSBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
