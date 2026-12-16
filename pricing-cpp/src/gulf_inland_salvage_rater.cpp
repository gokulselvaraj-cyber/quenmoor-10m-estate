// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandSalvageRater::GulfInlandSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland salvage");
    }
}

double GulfInlandSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandSalvageRater::baseRate(const GulfInlandSalvageInput& in) const {
    const double rate = lookup("GULF_INLAND_SALVAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfInlandSalvageRater::validate(const GulfInlandSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfInlandSalvageRater::rateCommissionForTerm(const GulfInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SALVAGE.COMMISSIONFORTERM", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandSalvageRater::rateDiscount(const GulfInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SALVAGE.DISCOUNT", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandSalvageRater::rateLevyByClass(const GulfInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SALVAGE.LEVYBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandSalvageRater::rateExcessByClass(const GulfInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SALVAGE.EXCESSBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandSalvageRater::rateReserveForPeril(const GulfInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SALVAGE.RESERVEFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandSalvageRater::rateExcessByAge(const GulfInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SALVAGE.EXCESSBYAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandSalvageRater::rateLevyByRoute(const GulfInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_SALVAGE.LEVYBYROUTE", 0.85);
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
