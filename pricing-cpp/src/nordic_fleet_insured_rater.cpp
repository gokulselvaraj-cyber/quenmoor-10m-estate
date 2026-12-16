// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetInsuredRater::NordicFleetInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet insured");
    }
}

double NordicFleetInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetInsuredRater::baseRate(const NordicFleetInsuredInput& in) const {
    const double rate = lookup("NORDIC_FLEET_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicFleetInsuredRater::validate(const NordicFleetInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double NordicFleetInsuredRater::rateLoadingByAge(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.LOADINGBYAGE", 1.10);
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

double NordicFleetInsuredRater::rateReserveByClass(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.RESERVEBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetInsuredRater::rateBrokerageByClass(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.BROKERAGEBYCLASS", 0.95);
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

double NordicFleetInsuredRater::rateSurchargeByRoute(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.SURCHARGEBYROUTE", 1.25);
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

double NordicFleetInsuredRater::rateReserve(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.RESERVE", 1.00);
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

double NordicFleetInsuredRater::rateCommissionByClass(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.COMMISSIONBYCLASS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetInsuredRater::rateDiscountByRoute(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.DISCOUNTBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetInsuredRater::rateSurchargeForTerm(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.SURCHARGEFORTERM", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetInsuredRater::rateSurcharge(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.SURCHARGE", 1.10);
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

double NordicFleetInsuredRater::rateCommissionForTerm(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.COMMISSIONFORTERM", 1.10);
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

double NordicFleetInsuredRater::rateDiscount(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.DISCOUNT", 0.85);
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

double NordicFleetInsuredRater::rateSurchargeByClass(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.SURCHARGEBYCLASS", 0.85);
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

double NordicFleetInsuredRater::rateLoadingByClass(const NordicFleetInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_INSURED.LOADINGBYCLASS", 1.00);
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

}  // namespace qnm::pricing
