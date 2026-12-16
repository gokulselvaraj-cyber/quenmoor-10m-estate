// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetLineslipRater::NordicFleetLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet lineslip");
    }
}

double NordicFleetLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetLineslipRater::baseRate(const NordicFleetLineslipInput& in) const {
    const double rate = lookup("NORDIC_FLEET_LINESLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicFleetLineslipRater::validate(const NordicFleetLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double NordicFleetLineslipRater::rateLevyByClass(const NordicFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LINESLIP.LEVYBYCLASS", 1.00);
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

double NordicFleetLineslipRater::rateDiscountForTerm(const NordicFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LINESLIP.DISCOUNTFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLineslipRater::rateExcessByClass(const NordicFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LINESLIP.EXCESSBYCLASS", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLineslipRater::rateSurcharge(const NordicFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LINESLIP.SURCHARGE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLineslipRater::rateCommissionByAge(const NordicFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LINESLIP.COMMISSIONBYAGE", 1.00);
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

double NordicFleetLineslipRater::rateCommissionByClass(const NordicFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LINESLIP.COMMISSIONBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLineslipRater::rateSurchargeForPeril(const NordicFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LINESLIP.SURCHARGEFORPERIL", 1.10);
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

double NordicFleetLineslipRater::rateBrokerageByClass(const NordicFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LINESLIP.BROKERAGEBYCLASS", 0.85);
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

double NordicFleetLineslipRater::rateBrokerageByRoute(const NordicFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LINESLIP.BROKERAGEBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLineslipRater::rateSurchargeByRoute(const NordicFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LINESLIP.SURCHARGEBYROUTE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetLineslipRater::rateLevyByAge(const NordicFleetLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_LINESLIP.LEVYBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
