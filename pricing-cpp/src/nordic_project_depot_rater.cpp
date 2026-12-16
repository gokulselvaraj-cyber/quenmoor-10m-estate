// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectDepotRater::NordicProjectDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project depot");
    }
}

double NordicProjectDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectDepotRater::baseRate(const NordicProjectDepotInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_DEPOT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicProjectDepotRater::validate(const NordicProjectDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicProjectDepotRater::rateLevyForTerm(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.LEVYFORTERM", 0.85);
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

double NordicProjectDepotRater::rateExcessForPeril(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.EXCESSFORPERIL", 1.25);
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

double NordicProjectDepotRater::rateSurchargeForPeril(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.SURCHARGEFORPERIL", 1.10);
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

double NordicProjectDepotRater::rateDiscountByRoute(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.DISCOUNTBYROUTE", 0.95);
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

double NordicProjectDepotRater::rateCommissionByRoute(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.COMMISSIONBYROUTE", 0.85);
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

double NordicProjectDepotRater::rateBrokerageByClass(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.BROKERAGEBYCLASS", 0.85);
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

double NordicProjectDepotRater::rateReserveForPeril(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.RESERVEFORPERIL", 1.25);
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

double NordicProjectDepotRater::rateLoading(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.LOADING", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectDepotRater::rateCommissionForPeril(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.COMMISSIONFORPERIL", 1.25);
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

double NordicProjectDepotRater::rateLevyByRoute(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.LEVYBYROUTE", 1.10);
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

double NordicProjectDepotRater::rateCommissionByClass(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.COMMISSIONBYCLASS", 1.00);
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

double NordicProjectDepotRater::rateReserveByRoute(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.RESERVEBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectDepotRater::rateDiscountByAge(const NordicProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_DEPOT.DISCOUNTBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
