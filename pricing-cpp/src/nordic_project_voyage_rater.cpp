// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectVoyageRater::NordicProjectVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project voyage");
    }
}

double NordicProjectVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectVoyageRater::baseRate(const NordicProjectVoyageInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_VOYAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicProjectVoyageRater::validate(const NordicProjectVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicProjectVoyageRater::rateCommissionByAge(const NordicProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VOYAGE.COMMISSIONBYAGE", 0.85);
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

double NordicProjectVoyageRater::rateReserveByRoute(const NordicProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VOYAGE.RESERVEBYROUTE", 1.00);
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

double NordicProjectVoyageRater::rateDiscountByAge(const NordicProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VOYAGE.DISCOUNTBYAGE", 1.00);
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

double NordicProjectVoyageRater::rateDiscountForTerm(const NordicProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VOYAGE.DISCOUNTFORTERM", 1.25);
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

double NordicProjectVoyageRater::rateSurchargeByRoute(const NordicProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VOYAGE.SURCHARGEBYROUTE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVoyageRater::rateCommissionForTerm(const NordicProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VOYAGE.COMMISSIONFORTERM", 0.85);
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

double NordicProjectVoyageRater::rateLevyForPeril(const NordicProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VOYAGE.LEVYFORPERIL", 1.00);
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

double NordicProjectVoyageRater::rateLevyByAge(const NordicProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VOYAGE.LEVYBYAGE", 1.25);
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

double NordicProjectVoyageRater::rateReserveByAge(const NordicProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VOYAGE.RESERVEBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVoyageRater::rateDiscountByRoute(const NordicProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VOYAGE.DISCOUNTBYROUTE", 0.85);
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

double NordicProjectVoyageRater::rateLoadingForPeril(const NordicProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VOYAGE.LOADINGFORPERIL", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectVoyageRater::rateLoadingByRoute(const NordicProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_VOYAGE.LOADINGBYROUTE", 1.10);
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

}  // namespace qnm::pricing
