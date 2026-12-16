// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectPerilRater::IberiaProjectPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project peril");
    }
}

double IberiaProjectPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectPerilRater::baseRate(const IberiaProjectPerilInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaProjectPerilRater::validate(const IberiaProjectPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double IberiaProjectPerilRater::rateReserve(const IberiaProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PERIL.RESERVE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPerilRater::rateBrokerageByAge(const IberiaProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PERIL.BROKERAGEBYAGE", 0.85);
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

double IberiaProjectPerilRater::rateBrokerage(const IberiaProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PERIL.BROKERAGE", 1.10);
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

double IberiaProjectPerilRater::rateLevyByClass(const IberiaProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PERIL.LEVYBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPerilRater::rateReserveForTerm(const IberiaProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PERIL.RESERVEFORTERM", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPerilRater::rateDiscountByAge(const IberiaProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PERIL.DISCOUNTBYAGE", 0.85);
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

double IberiaProjectPerilRater::rateDiscountByRoute(const IberiaProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PERIL.DISCOUNTBYROUTE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPerilRater::rateDiscountForTerm(const IberiaProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PERIL.DISCOUNTFORTERM", 1.00);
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

double IberiaProjectPerilRater::rateLevyForPeril(const IberiaProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PERIL.LEVYFORPERIL", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectPerilRater::rateLoadingByRoute(const IberiaProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_PERIL.LOADINGBYROUTE", 1.25);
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

}  // namespace qnm::pricing
